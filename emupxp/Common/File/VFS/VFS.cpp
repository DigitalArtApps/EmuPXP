#include <cstring>
#include "Common/Common.h"
#include "Common/Log.h"
#include "Common/File/VFS/VFS.h"
#include "Common/File/FileUtil.h"
#include "Common/File/AndroidStorage.h"
#include "Common/StringUtils.h"

VFS g_VFS;

void VFS::Register(std::string_view prefix, VFSBackend *reader) {
	if (reader) {
		entries_.push_back(VFSEntry{ prefix, reader });
		DEBUG_LOG(Log::IO, "Registered VFS for prefix %.*s: %s", STR_VIEW(prefix), reader->toString().c_str());
	} else {
		ERROR_LOG(Log::IO, "Trying to register null VFS backend for prefix %.*s", STR_VIEW(prefix));
	}
}

void VFS::Clear() {
	for (auto &entry : entries_) {
		delete entry.reader;
	}
	entries_.clear();
}

// TODO: Use Path more.
static bool IsLocalAbsolutePath(std::string_view path) {
	if (path.empty())
		return false;
	bool isUnixLocal = path[0] == '/';
#ifdef _WIN32
	bool isWindowsLocal = (path.size() >= 2 && isalpha((unsigned char)path[0]) && path[1] == ':') || startsWith(path, "\\\\") || startsWith(path, "//");
#else
	bool isWindowsLocal = false;
#endif
	bool isContentURI = Android_IsContentUri(path);
	return isUnixLocal || isWindowsLocal || isContentURI;
}

// This allows empty prefixes for multiple systems, which effectively becomes a union mount.
// Which is useful for PPSSPP's asset files, but not much else. We should use prefixes for everything.
template<class RetType, class Func>
inline RetType RouteVFSOperation(const std::vector<VFSEntry> &entries, std::string_view filename, Func func) {
	const int fn_len = (int)filename.length();
	bool fileSystemFound = false;
	for (const auto &entry : entries) {
		int prefix_len = (int)entry.prefix.length();
		if (prefix_len >= fn_len) continue;
		if (0 == memcmp(filename.data(), entry.prefix.data(), prefix_len)) {
			fileSystemFound = true;
			RetType result = func(entry.reader, filename.substr(prefix_len));
			if (result)
				return result;
			else
				continue;
			// INFO_LOG(Log::IO, "Prefix match: %s (%s) -> %s", entries[i].prefix, filename, filename + prefix_len);
			// Else try the other registered file systems.
		}
	}
	if (!fileSystemFound) {
		ERROR_LOG(Log::IO, "Missing filesystem for '%.*s'", STR_VIEW(filename));
	}  // Otherwise, the file was just missing. No need to log.
	return RetType();
}

// The returned data should be free'd with delete[].
uint8_t *VFS::ReadFile(std::string_view filename, size_t *size) {
	if (IsLocalAbsolutePath(filename)) {
		// Local path, not VFS.
		// INFO_LOG(Log::IO, "Not a VFS path: %.*s . Reading local file.", STR_VIEW(filename));
		return File::ReadLocalFile(Path(filename), size);
	}
	return RouteVFSOperation<uint8_t *>(entries_, filename, [size](VFSBackend *reader, std::string_view path) {
		return reader->ReadFile(path, size);
	});
}

bool VFS::GetFileListing(std::string_view path, std::vector<File::FileInfo> *listing, const char *filter) {
	if (IsLocalAbsolutePath(path)) {
		// Local path, not VFS.
		// INFO_LOG(Log::IO, "Not a VFS path: %s . Reading local directory.", path);
		File::GetFilesInDir(Path(path), listing, filter);
		return true;
	}
	return RouteVFSOperation<bool>(entries_, path, [listing, filter](VFSBackend *reader, std::string_view path) {
		return reader->GetFileListing(path, listing, filter);
	});
}

bool VFS::GetFileInfo(std::string_view path, File::FileInfo *info) {
	if (IsLocalAbsolutePath(path)) {
		// Local path, not VFS.
		// INFO_LOG(Log::IO, "Not a VFS path: %s . Getting local file info.", path);
		return File::GetFileInfo(Path(path), info);
	}
	return RouteVFSOperation<bool>(entries_, path, [info](VFSBackend *reader, std::string_view path) {
		return reader->GetFileInfo(path, info);
	});
}

bool VFS::Exists(std::string_view path) {
	if (IsLocalAbsolutePath(path)) {
		// Local path, not VFS.
		// INFO_LOG(Log::IO, "Not a VFS path: %s . Getting local file info.", path);
		return File::Exists(Path(path));
	}
	return RouteVFSOperation<bool>(entries_, path, [](VFSBackend *reader, std::string_view path) {
		return reader->Exists(path);
	});
}

#include <android/asset_manager.h>

class AndroidAssetFileReference : public VFSFileReference {
public:
	std::string path;
};

class AndroidAssetOpenFile : public VFSOpenFile {
public:
	~AndroidAssetOpenFile() {
		if (asset) AAsset_close(asset);
	}
	AAsset *asset = nullptr;
};

class AndroidAssetVFS : public VFSBackend {
public:
	AndroidAssetVFS(AAssetManager *mgr) : mgr_(mgr) {}

	uint8_t *ReadFile(std::string_view path, size_t *size) override {
		if (!mgr_) return nullptr;
		std::string cleanPath(path);
		if (cleanPath.rfind("assets/", 0) == 0) cleanPath = cleanPath.substr(7);
		if (cleanPath.rfind("/", 0) == 0) cleanPath = cleanPath.substr(1);

		AAsset *asset = AAssetManager_open(mgr_, cleanPath.c_str(), AASSET_MODE_BUFFER);
		if (!asset) return nullptr;

		off_t len = AAsset_getLength(asset);
		uint8_t *buffer = new uint8_t[len + 1];
		int read = AAsset_read(asset, buffer, len);
		if (read >= 0) {
			buffer[read] = 0;
			if (size) *size = (size_t)read;
		} else {
			delete[] buffer;
			buffer = nullptr;
			if (size) *size = 0;
		}
		AAsset_close(asset);
		return buffer;
	}

	bool GetFileListing(std::string_view path, std::vector<File::FileInfo> *listing, const char *filter = nullptr) override {
		return false;
	}

	VFSFileReference *GetFile(std::string_view path) override {
		if (!mgr_) return nullptr;
		std::string cleanPath(path);
		if (cleanPath.rfind("assets/", 0) == 0) cleanPath = cleanPath.substr(7);
		if (cleanPath.rfind("/", 0) == 0) cleanPath = cleanPath.substr(1);

		AAsset *asset = AAssetManager_open(mgr_, cleanPath.c_str(), AASSET_MODE_UNKNOWN);
		if (!asset) return nullptr;
		AAsset_close(asset);

		auto ref = new AndroidAssetFileReference();
		ref->path = cleanPath;
		return ref;
	}

	bool GetFileInfo(VFSFileReference *vfsReference, File::FileInfo *fileInfo) override {
		auto ref = (AndroidAssetFileReference *)vfsReference;
		if (!ref || !mgr_) return false;
		AAsset *asset = AAssetManager_open(mgr_, ref->path.c_str(), AASSET_MODE_UNKNOWN);
		if (!asset) return false;
		if (fileInfo) {
			fileInfo->size = AAsset_getLength(asset);
			fileInfo->exists = true;
			fileInfo->isDirectory = false;
		}
		AAsset_close(asset);
		return true;
	}

	void ReleaseFile(VFSFileReference *vfsReference) override {
		delete (AndroidAssetFileReference *)vfsReference;
	}

	VFSOpenFile *OpenFileForRead(VFSFileReference *vfsReference, size_t *size) override {
		auto ref = (AndroidAssetFileReference *)vfsReference;
		if (!ref || !mgr_) return nullptr;
		AAsset *asset = AAssetManager_open(mgr_, ref->path.c_str(), AASSET_MODE_BUFFER);
		if (!asset) return nullptr;
		if (size) *size = AAsset_getLength(asset);
		auto openFile = new AndroidAssetOpenFile();
		openFile->asset = asset;
		return openFile;
	}

	void Rewind(VFSOpenFile *vfsOpenFile) override {
		auto openFile = (AndroidAssetOpenFile *)vfsOpenFile;
		if (openFile && openFile->asset) {
			AAsset_seek(openFile->asset, 0, SEEK_SET);
		}
	}

	size_t Read(VFSOpenFile *vfsOpenFile, void *buffer, size_t length) override {
		auto openFile = (AndroidAssetOpenFile *)vfsOpenFile;
		if (!openFile || !openFile->asset) return 0;
		int read = AAsset_read(openFile->asset, buffer, length);
		return read > 0 ? (size_t)read : 0;
	}

	void CloseFile(VFSOpenFile *vfsOpenFile) override {
		delete (AndroidAssetOpenFile *)vfsOpenFile;
	}

	bool GetFileInfo(std::string_view path, File::FileInfo *info) override {
		if (!mgr_) return false;
		std::string cleanPath(path);
		if (cleanPath.rfind("assets/", 0) == 0) cleanPath = cleanPath.substr(7);
		if (cleanPath.rfind("/", 0) == 0) cleanPath = cleanPath.substr(1);

		AAsset *asset = AAssetManager_open(mgr_, cleanPath.c_str(), AASSET_MODE_UNKNOWN);
		if (!asset) return false;
		if (info) {
			info->size = AAsset_getLength(asset);
			info->exists = true;
			info->isDirectory = false;
		}
		AAsset_close(asset);
		return true;
	}

	std::string toString() const override { return "AndroidAssetVFS"; }

private:
	AAssetManager *mgr_ = nullptr;
};

AAssetManager *g_androidAssetManager = nullptr;

void InitAndroidAssetVFS(AAssetManager *mgr) {
	g_androidAssetManager = mgr;
	if (mgr) {
		g_VFS.Register("", new AndroidAssetVFS(mgr));
	}
}

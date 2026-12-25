#include <jni.h>
#include <android/log.h>
#include <android/native_window.h>
#include <android/native_window_jni.h>
#include <android/asset_manager.h>
#include <android/asset_manager_jni.h>
#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <SLES/OpenSLES.h>
#include <SLES/OpenSLES_Android.h>

#include <string>
#include <vector>
#include <unordered_map>
#include <thread>
#include <atomic>
#include <mutex>
#include <chrono>
#include <cmath>
#include <cstring>
#include <fstream>
#include <cstdarg>
#include <cerrno>
#include <sys/stat.h>
#include <sys/resource.h>
#include <fcntl.h>
#include <unistd.h>
#include <android/asset_manager.h>
#include <android/asset_manager_jni.h>

#include "libretro.h"
#include "Core/System.h"
#include "Common/File/VFS/VFS.h"

#define LOG_TAG "EmuPXP_NativeBridge"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)

static std::mutex g_surfaceMutex;
static ANativeWindow* g_nativeWindow = nullptr;
static EGLDisplay g_eglDisplay = EGL_NO_DISPLAY;
static EGLSurface g_eglSurface = EGL_NO_SURFACE;
static EGLContext g_eglContext = EGL_NO_CONTEXT;
static EGLConfig  g_eglConfig  = nullptr;

static std::thread g_emuThread;
static std::atomic<bool> g_emuRunning{false};
static std::atomic<bool> g_emuPaused{false};
static std::atomic<bool> g_isTurbo{false};

static std::string g_systemDir;
static std::string g_saveDir;
static std::string g_romPath;
static std::unordered_map<std::string, std::string> g_coreOptions;

static uint16_t g_padButtons = 0;
static int16_t g_analogLeftX = 0, g_analogLeftY = 0;
static int16_t g_analogRightX = 0, g_analogRightY = 0;
static int g_controllerType = 1;

AAssetManager* g_assetManager = nullptr;
static double g_fps = 60.0;
static double g_sampleRate = 44100.0;

// Sistema de Audio OpenSL ES Nativo
static SLObjectItf g_slEngineObject = nullptr;
static SLEngineItf g_slEngineEngine = nullptr;
static SLObjectItf g_slOutputMixObject = nullptr;
static SLObjectItf g_slPlayerObject = nullptr;
static SLPlayItf g_slPlayerPlay = nullptr;
static SLAndroidSimpleBufferQueueItf g_slBufferQueue = nullptr;

static constexpr size_t AUDIO_BUFFER_SIZE = 1024;
static int16_t g_audioRingBuffer[AUDIO_BUFFER_SIZE * 16];
static std::atomic<size_t> g_audioWritePos{0};
static std::atomic<size_t> g_audioReadPos{0};

static void slBufferCallback(SLAndroidSimpleBufferQueueItf bq, void *context) {
    static int16_t silence[AUDIO_BUFFER_SIZE] = {0};
    size_t writePos = g_audioWritePos.load();
    size_t readPos = g_audioReadPos.load();
    size_t available = (writePos >= readPos) ? (writePos - readPos) : (writePos + (AUDIO_BUFFER_SIZE * 16) - readPos);

    if (available >= AUDIO_BUFFER_SIZE) {
        size_t readIdx = readPos % (AUDIO_BUFFER_SIZE * 16);
        (*bq)->Enqueue(bq, &g_audioRingBuffer[readIdx], AUDIO_BUFFER_SIZE * sizeof(int16_t));
        g_audioReadPos.store((readPos + AUDIO_BUFFER_SIZE) % (AUDIO_BUFFER_SIZE * 16));
    } else {
        (*bq)->Enqueue(bq, silence, AUDIO_BUFFER_SIZE * sizeof(int16_t));
    }
}

static void initAudioPlayer(uint32_t sampleRate) {
    if (g_slEngineObject != nullptr) return;

    SLresult res = slCreateEngine(&g_slEngineObject, 0, nullptr, 0, nullptr, nullptr);
    if (res != SL_RESULT_SUCCESS) return;

    (*g_slEngineObject)->Realize(g_slEngineObject, SL_BOOLEAN_FALSE);
    (*g_slEngineObject)->GetInterface(g_slEngineObject, SL_IID_ENGINE, &g_slEngineEngine);

    (*g_slEngineEngine)->CreateOutputMix(g_slEngineEngine, &g_slOutputMixObject, 0, nullptr, nullptr);
    (*g_slOutputMixObject)->Realize(g_slOutputMixObject, SL_BOOLEAN_FALSE);

    SLDataLocator_AndroidSimpleBufferQueue locBufQueue = {SL_DATALOCATOR_ANDROIDSIMPLEBUFFERQUEUE, 2};
    SLDataFormat_PCM formatPcm = {
        SL_DATAFORMAT_PCM,
        2, // Stereo
        sampleRate * 1000,
        SL_PCMSAMPLEFORMAT_FIXED_16,
        SL_PCMSAMPLEFORMAT_FIXED_16,
        SL_SPEAKER_FRONT_LEFT | SL_SPEAKER_FRONT_RIGHT,
        SL_BYTEORDER_LITTLEENDIAN
    };
    SLDataSource audioSrc = {&locBufQueue, &formatPcm};

    SLDataLocator_OutputMix locOutMix = {SL_DATALOCATOR_OUTPUTMIX, g_slOutputMixObject};
    SLDataSink audioSnk = {&locOutMix, nullptr};

    const SLInterfaceID ids[2] = {SL_IID_BUFFERQUEUE, SL_IID_VOLUME};
    const SLboolean req[2] = {SL_BOOLEAN_TRUE, SL_BOOLEAN_TRUE};

    res = (*g_slEngineEngine)->CreateAudioPlayer(g_slEngineEngine, &g_slPlayerObject, &audioSrc, &audioSnk, 2, ids, req);
    if (res != SL_RESULT_SUCCESS) return;

    (*g_slPlayerObject)->Realize(g_slPlayerObject, SL_BOOLEAN_FALSE);

    (*g_slPlayerObject)->GetInterface(g_slPlayerObject, SL_IID_PLAY, &g_slPlayerPlay);
    (*g_slPlayerObject)->GetInterface(g_slPlayerObject, SL_IID_BUFFERQUEUE, &g_slBufferQueue);

    (*g_slBufferQueue)->RegisterCallback(g_slBufferQueue, slBufferCallback, nullptr);
    (*g_slPlayerPlay)->SetPlayState(g_slPlayerPlay, SL_PLAYSTATE_PLAYING);

    static int16_t initBuf[AUDIO_BUFFER_SIZE] = {0};
    (*g_slBufferQueue)->Enqueue(g_slBufferQueue, initBuf, sizeof(initBuf));
    (*g_slBufferQueue)->Enqueue(g_slBufferQueue, initBuf, sizeof(initBuf));
}

static void pauseAudioPlayer() {
    if (g_slPlayerPlay != nullptr) {
        (*g_slPlayerPlay)->SetPlayState(g_slPlayerPlay, SL_PLAYSTATE_PAUSED);
    }
}

static void resumeAudioPlayer() {
    if (g_slPlayerPlay != nullptr) {
        size_t writePos = g_audioWritePos.load();
        g_audioReadPos.store(writePos);
        (*g_slPlayerPlay)->SetPlayState(g_slPlayerPlay, SL_PLAYSTATE_PLAYING);
    }
}

static void shutdownAudioPlayer() {
    if (g_slPlayerObject) {
        (*g_slPlayerPlay)->SetPlayState(g_slPlayerPlay, SL_PLAYSTATE_STOPPED);
        (*g_slPlayerObject)->Destroy(g_slPlayerObject);
        g_slPlayerObject = nullptr;
    }
    if (g_slOutputMixObject) {
        (*g_slOutputMixObject)->Destroy(g_slOutputMixObject);
        g_slOutputMixObject = nullptr;
    }
    if (g_slEngineObject) {
        (*g_slEngineObject)->Destroy(g_slEngineObject);
        g_slEngineObject = nullptr;
    }
}

static void native_retro_log(enum retro_log_level level, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    int android_level = ANDROID_LOG_INFO;
    if (level == RETRO_LOG_DEBUG) android_level = ANDROID_LOG_DEBUG;
    else if (level == RETRO_LOG_WARN) android_level = ANDROID_LOG_WARN;
    else if (level == RETRO_LOG_ERROR) android_level = ANDROID_LOG_ERROR;
    __android_log_vprint(android_level, LOG_TAG, fmt, args);
    va_end(args);
}

// Callbacks de Libretro
static struct retro_hw_render_callback g_hwRenderCallback = {};
static std::atomic<bool> g_hwRenderCallbackValid{false};
static std::atomic<bool> g_contextResetPending{false};

static bool core_environment_cb(unsigned cmd, void *data) {
    switch (cmd) {
        case RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY: {
            const char **dir = (const char **)data;
            if (dir) *dir = g_systemDir.c_str();
            return true;
        }
        case RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY: {
            const char **dir = (const char **)data;
            if (dir) *dir = g_saveDir.c_str();
            return true;
        }
        case RETRO_ENVIRONMENT_GET_CAN_DUPLICATE: {
            bool *b = (bool *)data;
            if (b) *b = true;
            return true;
        }
        case RETRO_ENVIRONMENT_GET_LOG_INTERFACE: {
            struct retro_log_callback *cb = (struct retro_log_callback *)data;
            if (cb) {
                cb->log = native_retro_log;
            }
            return true;
        }
        case RETRO_ENVIRONMENT_SET_PIXEL_FORMAT: {
            return true;
        }
        case RETRO_ENVIRONMENT_GET_VARIABLE: {
            struct retro_variable *var = (struct retro_variable *)data;
            if (var && var->key) {
                auto it = g_coreOptions.find(var->key);
                if (it != g_coreOptions.end()) {
                    var->value = it->second.c_str();
                    return true;
                }
            }
            return false;
        }
        case RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE: {
            bool *b = (bool *)data;
            if (b) *b = false;
            return true;
        }
        case RETRO_ENVIRONMENT_GET_INPUT_BITMASKS: {
            bool *b = (bool *)data;
            if (b) *b = true;
            return true;
        }
        case RETRO_ENVIRONMENT_GET_FASTFORWARDING: {
            bool *b = (bool *)data;
            if (b) *b = g_isTurbo.load();
            return true;
        }
        case RETRO_ENVIRONMENT_SET_HW_RENDER: {
            struct retro_hw_render_callback *cb = (struct retro_hw_render_callback *)data;
            if (cb) {
                g_hwRenderCallback = *cb;
                g_hwRenderCallbackValid.store(true);
                g_contextResetPending.store(true);
                cb->get_current_framebuffer = []() -> uintptr_t { return 0; };
                cb->get_proc_address = [](const char *sym) -> retro_proc_address_t {
                    return (retro_proc_address_t)eglGetProcAddress(sym);
                };
            }
            return true;
        }
        default:
            return false;
    }
}

static void core_video_refresh_cb(const void *data, unsigned width, unsigned height, size_t pitch) {
    (void)data; (void)width; (void)height; (void)pitch;
}

static size_t core_audio_batch_cb(const int16_t *data, size_t frames) {
    if (!data || frames == 0) return 0;
    size_t count = frames * 2;
    size_t maxCapacity = AUDIO_BUFFER_SIZE * 16;
    size_t writePos = g_audioWritePos.load();

    for (size_t i = 0; i < count; i++) {
        g_audioRingBuffer[(writePos + i) % maxCapacity] = data[i];
    }
    g_audioWritePos.store((writePos + count) % maxCapacity);
    return frames;
}

static void core_audio_sample_cb(int16_t left, int16_t right) {
    int16_t samples[2] = {left, right};
    core_audio_batch_cb(samples, 1);
}

static void core_input_poll_cb() {}

static int16_t core_input_state_cb(unsigned port, unsigned device, unsigned index, unsigned id) {
    if (port != 0) return 0;

    if (device == RETRO_DEVICE_JOYPAD) {
        if (id == RETRO_DEVICE_ID_JOYPAD_MASK) {
            return static_cast<int16_t>(g_padButtons);
        }
        if (id <= 15) {
            return (g_padButtons & (1 << id)) ? 1 : 0;
        }
    } else if (device == RETRO_DEVICE_ANALOG) {
        if (index == RETRO_DEVICE_INDEX_ANALOG_LEFT) {
            return (id == RETRO_DEVICE_ID_ANALOG_X) ? g_analogLeftX : g_analogLeftY;
        } else if (index == RETRO_DEVICE_INDEX_ANALOG_RIGHT) {
            return (id == RETRO_DEVICE_ID_ANALOG_X) ? g_analogRightX : g_analogRightY;
        }
    }
    return 0;
}

#ifndef EGL_OPENGL_ES3_BIT
#define EGL_OPENGL_ES3_BIT 0x00000040
#endif

static void initEGL() {
    g_eglDisplay = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (g_eglDisplay == EGL_NO_DISPLAY) {
        LOGE("eglGetDisplay fallo");
        return;
    }

    if (!eglInitialize(g_eglDisplay, nullptr, nullptr)) {
        LOGE("eglInitialize fallo");
        return;
    }

    const EGLint attribs3[] = {
        EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
        EGL_RED_SIZE, 8,
        EGL_GREEN_SIZE, 8,
        EGL_BLUE_SIZE, 8,
        EGL_ALPHA_SIZE, 8,
        EGL_DEPTH_SIZE, 24,
        EGL_STENCIL_SIZE, 8,
        EGL_NONE
    };

    EGLint numConfigs = 0;
    eglChooseConfig(g_eglDisplay, attribs3, &g_eglConfig, 1, &numConfigs);

    if (numConfigs <= 0) {
        const EGLint attribs2[] = {
            EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
            EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
            EGL_RED_SIZE, 8,
            EGL_GREEN_SIZE, 8,
            EGL_BLUE_SIZE, 8,
            EGL_ALPHA_SIZE, 8,
            EGL_DEPTH_SIZE, 16,
            EGL_NONE
        };
        eglChooseConfig(g_eglDisplay, attribs2, &g_eglConfig, 1, &numConfigs);
    }

    if (numConfigs <= 0) {
        LOGE("eglChooseConfig fallo");
        return;
    }

    const EGLint contextAttribs3[] = {
        EGL_CONTEXT_CLIENT_VERSION, 3,
        EGL_NONE
    };

    g_eglContext = eglCreateContext(g_eglDisplay, g_eglConfig, EGL_NO_CONTEXT, contextAttribs3);
    if (g_eglContext == EGL_NO_CONTEXT) {
        LOGW("eglCreateContext GLES 3 fallo, intentando GLES 2 fallback...");
        const EGLint contextAttribs2[] = {
            EGL_CONTEXT_CLIENT_VERSION, 2,
            EGL_NONE
        };
        g_eglContext = eglCreateContext(g_eglDisplay, g_eglConfig, EGL_NO_CONTEXT, contextAttribs2);
    }

    if (g_eglContext == EGL_NO_CONTEXT) {
        LOGE("eglCreateContext fallo totalmente");
        return;
    }
    LOGI("Contexto EGL asignado exitosamente");
}

static void shutdownEGL() {
    if (g_eglDisplay != EGL_NO_DISPLAY) {
        eglMakeCurrent(g_eglDisplay, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        if (g_eglSurface != EGL_NO_SURFACE) {
            eglDestroySurface(g_eglDisplay, g_eglSurface);
            g_eglSurface = EGL_NO_SURFACE;
        }
        if (g_eglContext != EGL_NO_CONTEXT) {
            eglDestroyContext(g_eglDisplay, g_eglContext);
            g_eglContext = EGL_NO_CONTEXT;
        }
        eglTerminate(g_eglDisplay);
        g_eglDisplay = EGL_NO_DISPLAY;
    }
}

static void EmuLoopThread() {
    setpriority(PRIO_PROCESS, 0, -16);
    LOGI("Prioridad de hilo nativo ajustada a alta (-16)");
    initEGL();

    struct retro_system_av_info av_info;
    retro_get_system_av_info(&av_info);
    double targetFps = (av_info.timing.fps > 0) ? av_info.timing.fps : 60.0;
    g_fps = targetFps;
    g_sampleRate = (av_info.timing.sample_rate > 0) ? av_info.timing.sample_rate : 44100.0;

    initAudioPlayer(static_cast<uint32_t>(g_sampleRate));

    const auto frameDuration = std::chrono::microseconds(static_cast<int64_t>(1000000.0 / targetFps));

    while (g_emuRunning.load()) {
        {
            std::lock_guard<std::mutex> lock(g_surfaceMutex);
            if (g_nativeWindow != nullptr) {
                if (g_eglSurface == EGL_NO_SURFACE) {
                    g_eglSurface = eglCreateWindowSurface(g_eglDisplay, g_eglConfig, g_nativeWindow, nullptr);
                    if (g_eglSurface != EGL_NO_SURFACE) {
                        eglMakeCurrent(g_eglDisplay, g_eglSurface, g_eglSurface, g_eglContext);
                        eglSwapInterval(g_eglDisplay, 0);
                        int winWidth = ANativeWindow_getWidth(g_nativeWindow);
                        int winHeight = ANativeWindow_getHeight(g_nativeWindow);
                        if (winWidth > 0 && winHeight > 0) {
                            glViewport(0, 0, winWidth, winHeight);
                        }
                        LOGI("EGL Surface y Contexto OpenGL ES creados y vinculados correctamente (%dx%d)", winWidth, winHeight);
                        g_contextResetPending.store(true);
                    }
                }
            } else {
                if (g_eglSurface != EGL_NO_SURFACE) {
                    if (g_hwRenderCallbackValid.load() && g_hwRenderCallback.context_destroy) {
                        g_hwRenderCallback.context_destroy();
                    }
                    eglMakeCurrent(g_eglDisplay, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
                    eglDestroySurface(g_eglDisplay, g_eglSurface);
                    g_eglSurface = EGL_NO_SURFACE;
                }
            }
        }

        if (g_emuPaused.load()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
            continue;
        }

        if (g_eglSurface != EGL_NO_SURFACE) {
            bool isTurbo = g_isTurbo.load();
            PSP_CoreParameter().fastForward = isTurbo;

            int winWidth = ANativeWindow_getWidth(g_nativeWindow);
            int winHeight = ANativeWindow_getHeight(g_nativeWindow);
            if (winWidth > 0 && winHeight > 0) {
                PSP_CoreParameter().pixelWidth = winWidth;
                PSP_CoreParameter().pixelHeight = winHeight;
            }

            if (g_contextResetPending.load() && g_hwRenderCallbackValid.load()) {
                if (g_hwRenderCallback.context_reset) {
                    LOGI("Ejecutando context_reset() del Core Libretro (%dx%d)...", winWidth, winHeight);
                    g_hwRenderCallback.context_reset();
                }
                g_contextResetPending.store(false);

                // Instanciar reproductor OpenSL ES fresco e igualar punteros JUSTO al terminar context_reset() de la GPU
                shutdownAudioPlayer();
                g_audioWritePos.store(0);
                g_audioReadPos.store(0);
                initAudioPlayer(static_cast<uint32_t>(g_sampleRate));
                LOGI("[UNMINIMIZE-RESYNC] Reproductor OpenSL ES instanciado en sincronia 1:1 tras restauracion de GPU");
            }

            auto startTime = std::chrono::high_resolution_clock::now();

            {
                std::lock_guard<std::mutex> lock(g_surfaceMutex);
                retro_run();
                eglSwapBuffers(g_eglDisplay, g_eglSurface);
            }

            if (!g_isTurbo.load()) {
                auto endTime = std::chrono::high_resolution_clock::now();
                auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime);
                if (elapsed < frameDuration) {
                    std::this_thread::sleep_for(frameDuration - elapsed);
                }
            }
        } else {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }

    shutdownAudioPlayer();
    shutdownEGL();
}

extern "C" {

JavaVM *g_jvm = nullptr;
static jclass g_textRendererClass = nullptr;

extern "C" void SetLibretroJVM(JavaVM *vm);
extern "C" void InicializarCacheJNI(JNIEnv *env);

JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *reserved) {
    g_jvm = vm;
    SetLibretroJVM(vm);
    JNIEnv *env = nullptr;
    if (vm->GetEnv((void **)&env, JNI_VERSION_1_6) == JNI_OK) {
        InicializarCacheJNI(env);
        jclass localText = env->FindClass("org/ppsspp/ppsspp/TextRenderer");
        if (localText) {
            g_textRendererClass = (jclass)env->NewGlobalRef(localText);
            env->DeleteLocalRef(localText);
            LOGI("[EMUPXP-TEXT] JNI_OnLoad: TextRenderer class cached successfully! %p", g_textRendererClass);
        } else {
            env->ExceptionClear();
            LOGE("[EMUPXP-TEXT] JNI_OnLoad: Failed to find org/ppsspp/ppsspp/TextRenderer");
        }
    }
    return JNI_VERSION_1_6;
}

jclass getTextRendererClass(void) {
    return g_textRendererClass;
}

JNIEnv *getEnv(void) {
    JNIEnv *env = nullptr;
    if (g_jvm != nullptr) {
        if (g_jvm->GetEnv((void **)&env, JNI_VERSION_1_6) == JNI_EDETACHED) {
            g_jvm->AttachCurrentThread(&env, nullptr);
        }
    }
    return env;
}

jclass findClass(const char *name) {
    JNIEnv *env = getEnv();
    if (!env) return nullptr;
    return env->FindClass(name);
}

JNIEXPORT jboolean JNICALL Java_com_digitalart_emupxp_EmuladorNativo_inicializarCoreNativo(JNIEnv *env, jobject obj) {
    LOGI("Inicializando core nativo PPSSPP Libretro...");
    if (env) {
        JavaVM *vm = nullptr;
        if (env->GetJavaVM(&vm) == JNI_OK && vm) {
            g_jvm = vm;
            SetLibretroJVM(vm);
        }
        InicializarCacheJNI(env);
    }
    retro_set_environment(core_environment_cb);
    retro_set_video_refresh(core_video_refresh_cb);
    retro_set_audio_sample(core_audio_sample_cb);
    retro_set_audio_sample_batch(core_audio_batch_cb);
    retro_set_input_poll(core_input_poll_cb);
    retro_set_input_state(core_input_state_cb);

    retro_init();
    return JNI_TRUE;
}

JNIEXPORT void JNICALL Java_com_digitalart_emupxp_EmuladorNativo_setAssetManager(JNIEnv *env, jobject obj, jobject assetManager) {
    if (assetManager != nullptr) {
        AAssetManager *mgr = AAssetManager_fromJava(env, assetManager);
        InitAndroidAssetVFS(mgr);
        LOGI("AssetManager nativo asignado e inicializado en VFS");
    }
}

JNIEXPORT void JNICALL Java_com_digitalart_emupxp_EmuladorNativo_iniciarBucleNativo(JNIEnv *env, jobject obj) {
    if (!g_emuRunning.load()) {
        g_emuRunning.store(true);
        g_emuPaused.store(false);
        g_emuThread = std::thread(EmuLoopThread);
        LOGI("Bucle de emulacion nativo iniciado");
    } else if (g_emuPaused.load()) {
        g_emuPaused.store(false);
        LOGI("Bucle de emulacion nativo reanudado");
    }
}

JNIEXPORT void JNICALL Java_com_digitalart_emupxp_EmuladorNativo_detenerBucleNativo(JNIEnv *env, jobject obj) {
    if (g_emuRunning.load() && !g_emuPaused.load()) {
        g_emuPaused.store(true);
        shutdownAudioPlayer();
        LOGI("Bucle de emulacion nativo pausado y reproductor OpenSL ES destruido limpiamente");
    }
}

JNIEXPORT void JNICALL Java_com_digitalart_emupxp_EmuladorNativo_finalizarCoreNativo(JNIEnv *env, jobject obj) {
    LOGI("[NATIVE-LIFECYCLE] Finalizando core nativo y liberando hilos...");
    if (g_emuRunning.load()) {
        g_emuRunning.store(false);
        g_emuPaused.store(false);
        if (g_emuThread.joinable()) {
            g_emuThread.join();
        }
        LOGI("[NATIVE-LIFECYCLE] Hilo C++ finalizado y unido (joined)");
    }

    {
        std::lock_guard<std::mutex> lock(g_surfaceMutex);
        if (g_nativeWindow != nullptr) {
            ANativeWindow_release(g_nativeWindow);
            g_nativeWindow = nullptr;
        }
        shutdownEGL();
    }

    shutdownAudioPlayer();
    retro_unload_game();
    retro_deinit();

    g_audioWritePos.store(0);
    g_audioReadPos.store(0);

    LOGI("[NATIVE-LIFECYCLE] Core nativo descargado y 100%% de memoria/recursos liberados");
}

static void DiagnosticarISOYCore(const char *filePath, int fd) {
    LOGI("==================================================");
    LOGI("=== DIAGNOSTICO COMPLETO DEL CORE Y ARCHIVO ROM ===");
    LOGI("==================================================");

    // 1. Diagnóstico del Archivo ROM / ISO
    if (filePath != nullptr && std::strlen(filePath) > 0) {
        LOGI("[DIAG-ISO] Ruta recibida: %s", filePath);
        struct stat st;
        if (stat(filePath, &st) == 0) {
            LOGI("[DIAG-ISO] Tamanio del archivo: %lld bytes (%.2f MB)",
                 static_cast<long long>(st.st_size),
                 static_cast<double>(st.st_size) / (1024.0 * 1024.0));
            LOGI("[DIAG-ISO] Permiso de lectura: OK");
        } else {
            LOGE("[DIAG-ISO] Error al obtener 'stat' del archivo '%s': (errno %d: %s)",
                 filePath, errno, strerror(errno));
        }

        std::ifstream file(filePath, std::ios::binary);
        if (file.is_open()) {
            char magicCSO[4] = {0};
            file.read(magicCSO, 4);
            if (std::memcmp(magicCSO, "CISO", 4) == 0) {
                LOGI("[DIAG-ISO] Formato detectado: CSO (Compressed ISO)");
            } else {
                file.seekg(0x8000, std::ios::beg);
                char magicISO[6] = {0};
                file.read(magicISO, 6);
                if (std::memcmp(magicISO + 1, "CD001", 5) == 0) {
                    LOGI("[DIAG-ISO] Formato detectado: Standard ISO-9660 ('CD001' OK)");
                } else {
                    LOGW("[DIAG-ISO] Formato de imagen no estandar o ROM PSP binaria. Cabecera (4b): 0x%02X 0x%02X 0x%02X 0x%02X",
                         static_cast<unsigned char>(magicCSO[0]),
                         static_cast<unsigned char>(magicCSO[1]),
                         static_cast<unsigned char>(magicCSO[2]),
                         static_cast<unsigned char>(magicCSO[3]));
                }
            }
            file.close();
        } else {
            LOGE("[DIAG-ISO] No se pudo abrir el archivo directamente con std::ifstream");
        }
    } else if (fd >= 0) {
        LOGI("[DIAG-ISO] Descriptor de archivo (FD) recibido: %d", fd);
        struct stat st;
        if (fstat(fd, &st) == 0) {
            LOGI("[DIAG-ISO] Tamanio via fstat: %lld bytes (%.2f MB)",
                 static_cast<long long>(st.st_size),
                 static_cast<double>(st.st_size) / (1024.0 * 1024.0));
        } else {
            LOGE("[DIAG-ISO] fstat fallo para el FD %d: (errno %d: %s)", fd, errno, strerror(errno));
        }
    }

    // 2. Diagnóstico de Infraestructura
    LOGI("[DIAG-SYS] Directorio de Sistema: '%s'", g_systemDir.c_str());
    LOGI("[DIAG-SYS] Directorio de Guardado: '%s'", g_saveDir.c_str());

    std::string zimPath = g_systemDir + "/ppge_atlas.zim";
    struct stat zimSt;
    if (stat(zimPath.c_str(), &zimSt) == 0) {
        LOGI("[DIAG-SYS] ppge_atlas.zim ENCONTRADO en system: %lld bytes", static_cast<long long>(zimSt.st_size));
    } else {
        LOGE("[DIAG-SYS] ppge_atlas.zim NO ENCONTRADO en '%s' (errno %d: %s)", zimPath.c_str(), errno, strerror(errno));
    }

    LOGI("[DIAG-SYS] Opciones registradas en Core: %zu claves", g_coreOptions.size());
    for (const auto& kv : g_coreOptions) {
        LOGI("   - Opcion '%s' = '%s'", kv.first.c_str(), kv.second.c_str());
    }

    LOGI("[DIAG-GFX] Window Nativo (Surface): %s", g_nativeWindow != nullptr ? "DISPONIBLE" : "NULO");
    LOGI("[DIAG-GFX] EGL Display: %s", g_eglDisplay != EGL_NO_DISPLAY ? "ACTIVO" : "INACTIVO");
    LOGI("[DIAG-SND] OpenSL ES Engine: %s", g_slEngineObject != nullptr ? "INICIALIZADO" : "NO INICIALIZADO");

    // 3. Diagnóstico del Core PPSSPP Libretro
    struct retro_system_info sys_info;
    std::memset(&sys_info, 0, sizeof(sys_info));
    retro_get_system_info(&sys_info);
    LOGI("[DIAG-CORE] Library Name: '%s'", sys_info.library_name ? sys_info.library_name : "N/A");
    LOGI("[DIAG-CORE] Library Version: '%s'", sys_info.library_version ? sys_info.library_version : "N/A");
    LOGI("[DIAG-CORE] Valid Extensions: '%s'", sys_info.valid_extensions ? sys_info.valid_extensions : "N/A");
    LOGI("[DIAG-CORE] Need Full Path: %s", sys_info.need_fullpath ? "SI" : "NO");

    struct retro_system_av_info av_info;
    std::memset(&av_info, 0, sizeof(av_info));
    retro_get_system_av_info(&av_info);
    LOGI("[DIAG-CORE] Resolution: %dx%d (Max: %dx%d), Aspect Ratio: %.2f",
         av_info.geometry.base_width, av_info.geometry.base_height,
         av_info.geometry.max_width, av_info.geometry.max_height,
         av_info.geometry.aspect_ratio);
    LOGI("[DIAG-CORE] Timing: FPS=%.2f, SampleRate=%.2f Hz",
         av_info.timing.fps, av_info.timing.sample_rate);

    LOGI("==================================================");
}

JNIEXPORT jboolean JNICALL Java_com_digitalart_emupxp_EmuladorNativo_cargarRomNativa(JNIEnv *env, jobject obj, jstring rutaRom) {
    if (rutaRom == nullptr) return JNI_FALSE;
    const char *path = env->GetStringUTFChars(rutaRom, nullptr);

    if (g_emuRunning.load()) {
        g_emuRunning.store(false);
        if (g_emuThread.joinable()) {
            g_emuThread.join();
        }
        LOGI("[LOAD-GAME] Bucle nativo anterior detenido antes de cargar nueva ROM");
    }

    retro_unload_game();
    g_romPath = path;

    DiagnosticarISOYCore(path, -1);

    struct retro_game_info game_info;
    game_info.path = path;
    game_info.data = nullptr;
    game_info.size = 0;
    game_info.meta = nullptr;

    LOGI("[LOAD-GAME] Ejecutando retro_load_game para '%s'...", path);
    bool success = retro_load_game(&game_info);
    env->ReleaseStringUTFChars(rutaRom, path);

    LOGI("[LOAD-GAME] retro_load_game resultado final: %s (%d)", success ? "EXITO" : "FALLIDO", success ? 1 : 0);
    return success ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jboolean JNICALL Java_com_digitalart_emupxp_EmuladorNativo_cargarRomFd(JNIEnv *env, jobject obj, jint fd, jstring filename) {
    if (g_emuRunning.load()) {
        g_emuRunning.store(false);
        if (g_emuThread.joinable()) {
            g_emuThread.join();
        }
        LOGI("[LOAD-GAME] Bucle nativo anterior detenido antes de cargar nueva ROM");
    }

    retro_unload_game();

    std::string procPath = "/proc/self/fd/" + std::to_string(fd);
    g_romPath = procPath;

    DiagnosticarISOYCore(procPath.c_str(), fd);

    struct retro_game_info game_info;
    game_info.path = procPath.c_str();
    game_info.data = nullptr;
    game_info.size = 0;
    game_info.meta = nullptr;

    LOGI("[LOAD-GAME] Ejecutando retro_load_game con procPath '%s' (FD %d)...", procPath.c_str(), fd);
    bool success = retro_load_game(&game_info);
    LOGI("[LOAD-GAME] retro_load_game FD resultado final: %s (%d)", success ? "EXITO" : "FALLIDO", success ? 1 : 0);
    return success ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT void JNICALL Java_com_digitalart_emupxp_EmuladorNativo_setSurfaceNativo(JNIEnv *env, jobject obj, jobject surface) {
    std::lock_guard<std::mutex> lock(g_surfaceMutex);

    if (g_eglDisplay != EGL_NO_DISPLAY && g_eglSurface != EGL_NO_SURFACE) {
        if (g_hwRenderCallbackValid.load() && g_hwRenderCallback.context_destroy) {
            LOGI("Llamando a context_destroy() del Core Libretro...");
            g_hwRenderCallback.context_destroy();
        }
        eglMakeCurrent(g_eglDisplay, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        eglDestroySurface(g_eglDisplay, g_eglSurface);
        g_eglSurface = EGL_NO_SURFACE;
        LOGI("EGL Surface destruido en setSurfaceNativo");
    }

    if (g_nativeWindow != nullptr) {
        ANativeWindow_release(g_nativeWindow);
        g_nativeWindow = nullptr;
    }

    if (surface != nullptr) {
        g_nativeWindow = ANativeWindow_fromSurface(env, surface);
        if (g_nativeWindow != nullptr) {
            int winWidth = ANativeWindow_getWidth(g_nativeWindow);
            int winHeight = ANativeWindow_getHeight(g_nativeWindow);
            if (winWidth > 0 && winHeight > 0) {
                ANativeWindow_setBuffersGeometry(g_nativeWindow, winWidth, winHeight, WINDOW_FORMAT_RGBA_8888);
                PSP_CoreParameter().pixelWidth = winWidth;
                PSP_CoreParameter().pixelHeight = winHeight;
                LOGI("Surface nativo asignado correctamente (%dx%d)", winWidth, winHeight);
            } else {
                LOGI("Surface nativo asignado correctamente");
            }
        }
    } else {
        LOGI("Surface nativo liberado");
    }
}

JNIEXPORT void JNICALL Java_com_digitalart_emupxp_EmuladorNativo_setDirectoriosNativos(JNIEnv *env, jobject obj, jstring systemDir, jstring saveDir) {
    if (systemDir) {
        const char *sys = env->GetStringUTFChars(systemDir, nullptr);
        g_systemDir = sys;
        env->ReleaseStringUTFChars(systemDir, sys);
    }
    if (saveDir) {
        const char *sav = env->GetStringUTFChars(saveDir, nullptr);
        g_saveDir = sav;
        env->ReleaseStringUTFChars(saveDir, sav);
    }
    LOGI("Directorios nativos configurados: system=%s, save=%s", g_systemDir.c_str(), g_saveDir.c_str());
}

JNIEXPORT void JNICALL Java_com_digitalart_emupxp_EmuladorNativo_actualizarOpcionesCore(JNIEnv *env, jobject obj, jobjectArray keys, jobjectArray values) {
    if (!keys || !values) return;
    jsize count = env->GetArrayLength(keys);
    for (jsize i = 0; i < count; i++) {
        jstring k = (jstring)env->GetObjectArrayElement(keys, i);
        jstring v = (jstring)env->GetObjectArrayElement(values, i);
        if (k && v) {
            const char *keyStr = env->GetStringUTFChars(k, nullptr);
            const char *valStr = env->GetStringUTFChars(v, nullptr);
            g_coreOptions[keyStr] = valStr;
            env->ReleaseStringUTFChars(k, keyStr);
            env->ReleaseStringUTFChars(v, valStr);
        }
        if (k) env->DeleteLocalRef(k);
        if (v) env->DeleteLocalRef(v);
    }
    LOGI("Opciones de core actualizadas (%d claves)", count);
}

JNIEXPORT void JNICALL Java_com_digitalart_emupxp_EmuladorNativo_setTurboNativo(JNIEnv *env, jobject obj, jboolean enabled) {
    bool wasTurbo = g_isTurbo.exchange(enabled);
    PSP_CoreParameter().fastForward = enabled;

    if (wasTurbo && !enabled) {
        // Al salir del Turbo, aplicamos exactamente el mismo refresco limpio que al bloquear la pantalla:
        shutdownAudioPlayer();
        g_audioWritePos.store(0);
        g_audioReadPos.store(0);
        initAudioPlayer(static_cast<uint32_t>(g_sampleRate));
        LOGI("[TURBO-EXIT] Reproductor OpenSL ES refrescado limpiamente tras salir del Turbo");
    } else {
        LOGI("Modo Turbo configurado: %d (anterior: %d)", enabled ? 1 : 0, wasTurbo ? 1 : 0);
    }
}

JNIEXPORT void JNICALL Java_com_digitalart_emupxp_EmuladorNativo_setTipoControlNativo(JNIEnv *env, jobject obj, jint type) {
    g_controllerType = type;
    retro_set_controller_port_device(0, type);
    LOGI("Tipo de control nativo configurado: %d", type);
}

JNIEXPORT jboolean JNICALL Java_com_digitalart_emupxp_EmuladorNativo_saveState(JNIEnv *env, jobject obj, jstring path) {
    if (!path) return JNI_FALSE;
    const char *filePath = env->GetStringUTFChars(path, nullptr);

    bool wasPaused = g_emuPaused.exchange(true);
    std::lock_guard<std::mutex> lock(g_surfaceMutex);

    size_t size = retro_serialize_size();
    if (size == 0) {
        g_emuPaused.store(wasPaused);
        env->ReleaseStringUTFChars(path, filePath);
        return JNI_FALSE;
    }

    std::vector<uint8_t> buffer(size);
    bool ok = retro_serialize(buffer.data(), size);
    if (ok) {
        std::ofstream out(filePath, std::ios::binary);
        if (out.is_open()) {
            out.write(reinterpret_cast<const char*>(buffer.data()), size);
            out.close();
            LOGI("State guardado exitosamente en: %s (%zu bytes)", filePath, size);
        } else {
            ok = false;
        }
    }

    g_emuPaused.store(wasPaused);
    env->ReleaseStringUTFChars(path, filePath);
    return ok ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jboolean JNICALL Java_com_digitalart_emupxp_EmuladorNativo_loadState(JNIEnv *env, jobject obj, jstring path) {
    if (!path) return JNI_FALSE;
    const char *filePath = env->GetStringUTFChars(path, nullptr);

    std::ifstream in(filePath, std::ios::binary | std::ios::ate);
    if (!in.is_open()) {
        env->ReleaseStringUTFChars(path, filePath);
        return JNI_FALSE;
    }

    std::streamsize size = in.tellg();
    in.seekg(0, std::ios::beg);

    std::vector<uint8_t> buffer(size);
    if (!in.read(reinterpret_cast<char*>(buffer.data()), size)) {
        in.close();
        env->ReleaseStringUTFChars(path, filePath);
        return JNI_FALSE;
    }
    in.close();

    bool wasPaused = g_emuPaused.exchange(true);
    std::lock_guard<std::mutex> lock(g_surfaceMutex);

    bool ok = retro_unserialize(buffer.data(), size);
    LOGI("State cargado exitosamente desde: %s (%zu bytes), res: %d", filePath, static_cast<size_t>(size), ok ? 1 : 0);

    g_emuPaused.store(wasPaused);
    env->ReleaseStringUTFChars(path, filePath);
    return ok ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT void JNICALL Java_com_digitalart_emupxp_EmuladorNativo_updateInput(JNIEnv *env, jobject obj, jint keyCode, jboolean pressed) {
    int retroId = -1;
    switch (keyCode) {
        case 0:  retroId = RETRO_DEVICE_ID_JOYPAD_B;      break; // Cross (X)
        case 1:  retroId = RETRO_DEVICE_ID_JOYPAD_Y;      break; // Square (□)
        case 2:  retroId = RETRO_DEVICE_ID_JOYPAD_SELECT; break; // Select
        case 3:  retroId = RETRO_DEVICE_ID_JOYPAD_START;  break; // Start
        case 4:  retroId = RETRO_DEVICE_ID_JOYPAD_UP;     break; // D-Pad Up
        case 5:  retroId = RETRO_DEVICE_ID_JOYPAD_DOWN;   break; // D-Pad Down
        case 6:  retroId = RETRO_DEVICE_ID_JOYPAD_LEFT;   break; // D-Pad Left
        case 7:  retroId = RETRO_DEVICE_ID_JOYPAD_RIGHT;  break; // D-Pad Right
        case 8:  retroId = RETRO_DEVICE_ID_JOYPAD_A;      break; // Circle (O)
        case 9:  retroId = RETRO_DEVICE_ID_JOYPAD_X;      break; // Triangle (△)
        case 10: retroId = RETRO_DEVICE_ID_JOYPAD_L;      break; // L1
        case 11: retroId = RETRO_DEVICE_ID_JOYPAD_R;      break; // R1
        case 12: retroId = RETRO_DEVICE_ID_JOYPAD_L2;     break; // L2
        case 13: retroId = RETRO_DEVICE_ID_JOYPAD_R2;     break; // R2
        case 14: retroId = RETRO_DEVICE_ID_JOYPAD_L3;     break; // L3
        case 15: retroId = RETRO_DEVICE_ID_JOYPAD_R3;     break; // R3
        default: break;
    }

    if (retroId >= 0) {
        if (pressed) {
            g_padButtons |= (1 << retroId);
        } else {
            g_padButtons &= ~(1 << retroId);
        }
    }
}

JNIEXPORT void JNICALL Java_com_digitalart_emupxp_EmuladorNativo_updateAnalogInput(JNIEnv *env, jobject obj, jfloat x, jfloat y) {
    g_analogLeftX = static_cast<int16_t>(x * 32767.0f);
    g_analogLeftY = static_cast<int16_t>(y * 32767.0f);
}

JNIEXPORT void JNICALL Java_com_digitalart_emupxp_EmuladorNativo_updateRightAnalogInput(JNIEnv *env, jobject obj, jfloat x, jfloat y) {
    g_analogRightX = static_cast<int16_t>(x * 32767.0f);
    g_analogRightY = static_cast<int16_t>(y * 32767.0f);
}

JNIEXPORT jdouble JNICALL Java_com_digitalart_emupxp_EmuladorNativo_getNativeFps(JNIEnv *env, jobject obj) {
    return g_fps;
}

JNIEXPORT jdouble JNICALL Java_com_digitalart_emupxp_EmuladorNativo_getNativeSampleRate(JNIEnv *env, jobject obj) {
    return g_sampleRate;
}

} // extern "C"

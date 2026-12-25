#ifndef RAPIDJSON_DOCUMENT_H
#define RAPIDJSON_DOCUMENT_H

namespace rapidjson {
    class Document {
    public:
        bool Parse(const char*) { return false; }
        bool HasParseError() const { return true; }
    };
}

#endif

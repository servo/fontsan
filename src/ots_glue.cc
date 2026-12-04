// Copyright 2015 The Servo Project Developers.
//
// Use of this source code is governed by a BSD-style license
// that can be found in the LICENSE file.

#include <stdint.h>

#include "opentype-sanitiser.h"


extern "C" {
    int RustOTSStream_WriteRaw(void *stream, const void *data, size_t length);
    int RustOTSStream_Seek(void *stream, off_t position);
    off_t RustOTSStream_Tell(void *stream);
    int RustOTSContext_GetTableAction(void *context, uint32_t tag);
}

class RustOTSStream : public ots::OTSStream {
public:
    RustOTSStream(void *stream) : stream(stream) { }

    virtual size_t size() {
        // Matches `OTS_MAX_DECOMPRESSED_FILE_SIZE`
        return 300UL * 1024UL * 1024UL;
    }

    virtual bool WriteRaw(const void *data, size_t length) {
        return RustOTSStream_WriteRaw(stream, data, length);
    }

    virtual bool Seek(off_t position) {
        return RustOTSStream_Seek(stream, position);
    }

    virtual off_t Tell() const {
        return RustOTSStream_Tell(stream);
    }

private:
    void *stream; // pointer to Rust object
};

class RustOTSContext : public ots::OTSContext {
public:
    RustOTSContext(void *context) : context(context) { }

    virtual ots::TableAction GetTableAction(uint32_t tag) {
        return static_cast<ots::TableAction>(RustOTSContext_GetTableAction(context, tag));
    }

private:
    void *context; // pointer to Rust object
};


extern "C" int RustOTS_Process(void *contextPtr, void *streamPtr, const uint8_t *data, size_t length) {
    RustOTSStream stream(streamPtr);
    RustOTSContext context(contextPtr);
    return context.Process(&stream, data, length);
}

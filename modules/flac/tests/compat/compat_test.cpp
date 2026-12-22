#ifndef FLAC__NO_DLL
#define FLAC__NO_DLL
#endif
#include <FLAC/all.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.flac exposes version and creates an encoder", tag{"compat"}, [] {
    expect(eq(std::string_view{FLAC__VERSION_STRING}, std::string_view{"1.5.0"}));
    FLAC__StreamEncoder* enc = FLAC__stream_encoder_new();
    expect(enc != nullptr);
    FLAC__stream_encoder_delete(enc);
}};

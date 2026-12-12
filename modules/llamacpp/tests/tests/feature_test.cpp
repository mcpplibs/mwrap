// The llamacpp feature brings mcpplibs.mwrap.llamacpp, version b10069 with its CPU backend: the
// library initializes and answers about itself (a model is not downloaded here; llama.cpp-m's
// own CI decodes one).
#include <cstring>

import mcpplibs.mwrap.llamacpp;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace macros = mcpplibs::mwrap::llamacpp::macros;

static_assert(macros::LLAMA_DEFAULT_SEED == 0xFFFFFFFFu);
static_assert(macros::LLAMA_TOKEN_NULL == llama_token{-1});

UTest llamacpp_feature_test{"the llamacpp feature", tag{"feature"}, [] {
    llama_backend_init();
    expect(!(llama_max_devices() < 1));
    expect(ne(std::strlen(llama_print_system_info()), 0));
    llama_model_params params = llama_model_default_params();
    expect(!(params.n_gpu_layers < -1));
    llama_backend_free();
}};

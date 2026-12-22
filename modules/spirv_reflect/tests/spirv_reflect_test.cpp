import std;
import mcpplibs.mwrap.spirv_reflect;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

constexpr std::uint32_t op(std::uint16_t word_count, std::uint16_t opcode) {
    return (static_cast<std::uint32_t>(word_count) << 16) | opcode;
}

// Synthesized minimal valid SPIR-V 1.6 compute shader:
//   OpCapability Shader
//   OpMemoryModel Logical GLSL450
//   OpEntryPoint GLCompute %4 "main"
//   OpExecutionMode %4 LocalSize 1 1 1
//   OpName %4 "main"
//   %1 = OpTypeVoid
//   %2 = OpTypeFunction %1
//   %4 = OpFunction %1 None %2
//   %3 = OpLabel
//   OpReturn
//   OpFunctionEnd
constexpr std::array<std::uint32_t, 39> kMinimalComputeSpv = {
    0x07230203u, 0x00010600u, 0u, 5u, 0u,
    op(2, 17), 1u,                                   // OpCapability Shader
    op(3, 14), 0u, 1u,                               // OpMemoryModel Logical GLSL450
    op(5, 15), 5u, 4u, 0x6E69616Du, 0u,              // OpEntryPoint GLCompute %4 "main"
    op(6, 16), 4u, 17u, 1u, 1u, 1u,                  // OpExecutionMode %4 LocalSize 1 1 1
    op(4, 5), 4u, 0x6E69616Du, 0u,                   // OpName %4 "main"
    op(2, 19), 1u,                                   // %1 = OpTypeVoid
    op(3, 33), 2u, 1u,                               // %2 = OpTypeFunction %1
    op(5, 54), 1u, 4u, 0u, 2u,                       // %4 = OpFunction %1 None %2
    op(2, 248), 3u,                                  // %3 = OpLabel
    op(1, 253),                                      // OpReturn
    op(1, 56),                                       // OpFunctionEnd
};

}  // namespace

UTest reflect_minimal_compute{"reflect synthesized minimal compute shader", tag{"api"}, [] {
    SpvReflectShaderModule mod{};
    SpvReflectResult rc = spvReflectCreateShaderModule(
        kMinimalComputeSpv.size() * sizeof(std::uint32_t), kMinimalComputeSpv.data(), &mod);
    expect(fatal(eq(rc, SPV_REFLECT_RESULT_SUCCESS)));
    expect(eq(spvReflectGetCodeSize(&mod), static_cast<std::uint32_t>(kMinimalComputeSpv.size() * sizeof(std::uint32_t))));
    expect(spvReflectGetCode(&mod) != nullptr);
    expect(eq(mod.shader_stage, SPV_REFLECT_SHADER_STAGE_COMPUTE_BIT));
    expect(fatal(mod.entry_point_name != nullptr));
    expect(eq(std::string_view{mod.entry_point_name}, std::string_view{"main"}));

    const SpvReflectEntryPoint *ep = spvReflectGetEntryPoint(&mod, "main");
    expect(fatal(ep != nullptr));
    expect(eq(ep->local_size.x, 1u));
    expect(eq(ep->local_size.y, 1u));
    expect(eq(ep->local_size.z, 1u));

    std::uint32_t set_count = 0;
    expect(eq(spvReflectEnumerateDescriptorSets(&mod, &set_count, nullptr), SPV_REFLECT_RESULT_SUCCESS));
    expect(eq(set_count, 0u));

    std::uint32_t pc_count = 0;
    expect(eq(spvReflectEnumeratePushConstantBlocks(&mod, &pc_count, nullptr), SPV_REFLECT_RESULT_SUCCESS));
    expect(eq(pc_count, 0u));

    expect(spvReflectSourceLanguage(mod.source_language) != nullptr);
    spvReflectDestroyShaderModule(&mod);
}};

UTest reflect_with_the_class{"spv_reflect::ShaderModule, the header's C++ interface", tag{"api"}, [] {
    const std::vector<std::uint32_t> code{kMinimalComputeSpv.begin(), kMinimalComputeSpv.end()};
    spv_reflect::ShaderModule mod{code};
    expect(fatal(eq(mod.GetResult(), SPV_REFLECT_RESULT_SUCCESS)));
    expect(eq(mod.GetCodeSize(), static_cast<std::uint32_t>(code.size() * sizeof(std::uint32_t))));
    expect(eq(mod.GetShaderStage(), SPV_REFLECT_SHADER_STAGE_COMPUTE_BIT));
    expect(eq(std::string_view{mod.GetEntryPointName()}, std::string_view{"main"}));
    std::uint32_t set_count = 1;
    expect(eq(mod.EnumerateDescriptorSets(&set_count, nullptr), SPV_REFLECT_RESULT_SUCCESS));
    expect(eq(set_count, 0u));

    spv_reflect::ShaderModule moved{std::move(mod)};
    expect(eq(moved.GetEntryPointCount(), 1u));
}};

UTest reflect_error_paths{"invalid magic and short buffer errors", tag{"api"}, [] {
    SpvReflectShaderModule mod{};
    constexpr std::array<std::uint32_t, 5> bad_magic = {0xDEADBEEFu, 0u, 0u, 1u, 0u};
    expect(eq(spvReflectCreateShaderModule(bad_magic.size() * sizeof(std::uint32_t), bad_magic.data(), &mod),
              SPV_REFLECT_RESULT_ERROR_SPIRV_INVALID_MAGIC_NUMBER));
    expect(eq(spvReflectCreateShaderModule(4, bad_magic.data(), &mod),
              SPV_REFLECT_RESULT_ERROR_SPIRV_INVALID_CODE_SIZE));
    expect(eq(spvReflectCreateShaderModule(0, nullptr, &mod),
              SPV_REFLECT_RESULT_ERROR_SPIRV_INVALID_CODE_SIZE));
    spvReflectDestroyShaderModule(&mod);
}};

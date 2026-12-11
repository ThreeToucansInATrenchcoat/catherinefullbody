#include <cstdlib>
#include <cstring>
#include <spirv-tools/libspirv.h>
extern "C" int catherine_spirv_tool(int operation, const void *input, size_t size, unsigned version,
                                    void **output, size_t *length) {
    *output = nullptr;
    *length = 0;
    spv_target_env env = SPV_ENV_VULKAN_1_2;
    if (operation == 0)
        env = SPV_ENV_UNIVERSAL_1_6;
    if (operation == 1) {
        switch (version) {
        case 0x10000:
            env = SPV_ENV_UNIVERSAL_1_0;
            break;
        case 0x10100:
            env = SPV_ENV_UNIVERSAL_1_1;
            break;
        case 0x10200:
            env = SPV_ENV_UNIVERSAL_1_2;
            break;
        case 0x10300:
            env = SPV_ENV_UNIVERSAL_1_3;
            break;
        case 0x10400:
            env = SPV_ENV_UNIVERSAL_1_4;
            break;
        case 0x10500:
            env = SPV_ENV_UNIVERSAL_1_5;
            break;
        default:
            env = SPV_ENV_UNIVERSAL_1_6;
        }
    }
    auto context = spvContextCreate(env);
    spv_diagnostic diagnostic = nullptr;
    spv_result_t result = SPV_ERROR_INTERNAL;
    auto copy = [&](const void *data, size_t bytes) {
        *output = malloc(bytes + 1);
        if (!*output)
            return false;
        memcpy(*output, data, bytes);
        static_cast<char *>(*output)[bytes] = 0;
        *length = bytes;
        return true;
    };
    if (operation == 0) {
        spv_text text = nullptr;
        result = spvBinaryToText(context, static_cast<const uint32_t *>(input), size / 4,
                                 SPV_BINARY_TO_TEXT_OPTION_NO_HEADER | SPV_BINARY_TO_TEXT_OPTION_INDENT,
                                 &text, &diagnostic);
        if (result == SPV_SUCCESS && !copy(text->str, text->length))
            result = SPV_ERROR_OUT_OF_MEMORY;
        spvTextDestroy(text);
    } else if (operation == 1) {
        spv_binary binary = nullptr;
        result =
            spvTextToBinaryWithOptions(context, static_cast<const char *>(input), size,
                                       SPV_TEXT_TO_BINARY_OPTION_PRESERVE_NUMERIC_IDS, &binary, &diagnostic);
        if (result == SPV_SUCCESS && !copy(binary->code, binary->wordCount * 4))
            result = SPV_ERROR_OUT_OF_MEMORY;
        spvBinaryDestroy(binary);
    } else {
        spv_const_binary_t binary = {static_cast<const uint32_t *>(input), size / 4};
        result = spvValidate(context, &binary, &diagnostic);
    }
    if (result != SPV_SUCCESS && diagnostic && diagnostic->error)
        copy(diagnostic->error, strlen(diagnostic->error));
    spvDiagnosticDestroy(diagnostic);
    spvContextDestroy(context);
    return result == SPV_SUCCESS ? 0 : 1;
}
extern "C" void catherine_spirv_free(void *memory) { free(memory); }

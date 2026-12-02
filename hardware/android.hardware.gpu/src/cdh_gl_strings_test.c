// cdh_gl_shader_patch.h 与 cdh_gl_strings.c 宿主单元测试：
// 覆盖 GLSL ES 310/320 降级、fma 宏注入、显式 length[] 同步扩长、
// '=' 精确扩展剥离及 glGetString/glGetIntegerv(GL_NUM_EXTENSIONS)/glGetStringi 一致性。
#define CDH_GL_STRINGS_HOST_TEST 1
#define CDH_HAS_GLGETSTRING 1
#define CDH_HAS_GLGETSTRINGI 1
#define CDH_HAS_GLDISABLEVERTEXATTRIBARRAY 1
#define CDH_ID_GL_VENDOR "ARM"
#define CDH_ID_GL_RENDERER "Mali-G57 MC2"
#define CDH_ID_GL_VERSION "OpenGL ES 3.2 v1.r49p1"
#define CDH_ID_GL_EXT_STRIP \
    "GL_MESA_,=GL_EXT_draw_buffers,=GL_OES_texture_float,=GL_EXT_texture_storage_compression"
#define CDH_GPU_CFG_PATH "/nonexistent/cdh_test_gpu_id.cfg"

#include "cdh_gl_strings.c"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_single_chunk_320_with_extension(void) {
    const char *src =
        "#version 320 es\n"
        "#extension GL_EXT_shader_framebuffer_fetch : require\n"
        "precision mediump float;\n"
        "vec4 f(vec4 a, vec4 b, vec4 c) { return fma(a, b, c); }\n";
    const char *arr[1] = {src};
    cdh_patched_sources_t res;
    cdh_prepare_patched_sources(1, arr, NULL, &res);
    assert(res.patched == 1);
    assert(res.lens == NULL);
    assert(strncmp(res.ptrs[0], "#version 300 es\n#ifndef fma\n", 28) == 0);
    // 确保预处理宏位于 #extension 之前且保留了完整函数体（不被截断）
    const char *ext = strstr(res.ptrs[0], "#extension GL_EXT_shader_framebuffer_fetch");
    const char *endif_pos = strstr(res.ptrs[0], "#endif\n");
    assert(endif_pos != NULL && ext != NULL && endif_pos < ext);
    assert(strstr(res.ptrs[0], "return fma(a, b, c);") != NULL);
    cdh_free_patched_sources(&res);
}

static void test_explicit_length_array_prevents_truncation(void) {
    // 尾部附带垃圾字节，通过显式 length[0] 限定真实范围，验证 length 扩增且不含垃圾尾部。
    const char *chunk0 = "#version 310 es\nvoid main() { float x = fma(1.0, 2.0, 3.0); }GARBAGE";
    const char *chunk1 = "/* tail */GARBAGE";
    const char *arr[2] = {chunk0, chunk1};
    int len0 = (int)(strstr(chunk0, "GARBAGE") - chunk0);
    int len1 = (int)(strstr(chunk1, "GARBAGE") - chunk1);
    int lens[2] = {len0, len1};

    cdh_patched_sources_t res;
    cdh_prepare_patched_sources(2, arr, lens, &res);
    assert(res.patched == 1);
    assert(res.lens != NULL);
    assert(res.lens[0] == len0 + (int)(sizeof(CDH_FMA_POLYFILL) - 1));
    assert(res.ptrs[1] == chunk1);
    assert(res.lens[1] == len1);
    assert(strstr(res.ptrs[0], "GARBAGE") == NULL);
    assert(strstr(res.ptrs[0], "#version 300 es\n") != NULL);
    assert(strstr(res.ptrs[0], "float x = fma(1.0, 2.0, 3.0); }") != NULL);
    cdh_free_patched_sources(&res);
}

static void test_no_newline_header_chunk(void) {
    const char *chunk0 = "#version 320 es";
    const char *chunk1 = "\nvoid main() {}\n";
    const char *arr[2] = {chunk0, chunk1};
    int lens[2] = {15, -1};

    cdh_patched_sources_t res;
    cdh_prepare_patched_sources(2, arr, lens, &res);
    assert(res.patched == 1);
    assert(res.lens[0] == (int)(15 + 1 + (sizeof(CDH_FMA_POLYFILL) - 1)));
    assert(strncmp(res.ptrs[0], "#version 300 es\n", 16) == 0);
    assert(strcmp(res.ptrs[0] + 16, CDH_FMA_POLYFILL) == 0);
    assert(res.ptrs[1] == chunk1);
    assert(res.lens[1] == -1);
    cdh_free_patched_sources(&res);
}

static void test_300_es_untouched(void) {
    const char *src = "#version 300 es\nvoid main() {}\n";
    const char *arr[1] = {src};
    cdh_patched_sources_t res;
    cdh_prepare_patched_sources(1, arr, NULL, &res);
    assert(res.patched == 0);
    cdh_free_patched_sources(&res);
}

static const unsigned char *host_fake_glGetString(unsigned int name) {
    if (name == CDH_GL_EXTENSIONS) {
        return (const unsigned char *)
            "GL_EXT_debug_marker "
            "GL_MESA_framebuffer_flip_y "
            "GL_EXT_draw_buffers "
            "GL_EXT_draw_buffers_indexed "
            "GL_OES_texture_float "
            "GL_OES_texture_float_linear "
            "GL_EXT_texture_storage "
            "GL_EXT_texture_storage_compression "
            "GL_OES_vertex_array_object";
    }
    return NULL;
}

static void test_ext_strip_exact_and_glgetstringi(void) {
    cdh_ovr_glGetString = (void *)&host_fake_glGetString;

    assert(cdh_stripped("GL_MESA_framebuffer_flip_y", strlen("GL_MESA_framebuffer_flip_y")) == 1);
    assert(cdh_stripped("GL_EXT_draw_buffers", strlen("GL_EXT_draw_buffers")) == 1);
    assert(cdh_stripped("GL_OES_texture_float", strlen("GL_OES_texture_float")) == 1);
    assert(cdh_stripped("GL_EXT_texture_storage_compression",
                        strlen("GL_EXT_texture_storage_compression")) == 1);
    // 同前缀但非精确匹配的真机扩展必须保留
    assert(cdh_stripped("GL_EXT_draw_buffers_indexed", strlen("GL_EXT_draw_buffers_indexed")) == 0);
    assert(cdh_stripped("GL_OES_texture_float_linear", strlen("GL_OES_texture_float_linear")) == 0);
    assert(cdh_stripped("GL_EXT_texture_storage", strlen("GL_EXT_texture_storage")) == 0);

    const char *expected[] = {
        "GL_EXT_debug_marker",
        "GL_EXT_draw_buffers_indexed",
        "GL_OES_texture_float_linear",
        "GL_EXT_texture_storage",
        "GL_OES_vertex_array_object",
        "GL_ARM_mali_program_binary",
        "GL_ARM_mali_shader_binary",
        "GL_ARM_rgba8",
    };
    const int expected_n = (int)(sizeof(expected) / sizeof(expected[0]));

    int num_exts = -1;
    glGetIntegerv(CDH_GL_NUM_EXTENSIONS, &num_exts);
    assert(num_exts == expected_n);

    const char *joined = (const char *)glGetString(CDH_GL_EXTENSIONS);
    assert(joined != NULL);

    char rebuilt[2048] = {0};
    size_t pos = 0;
    for (int i = 0; i < num_exts; i++) {
        const char *item = (const char *)glGetStringi(CDH_GL_EXTENSIONS, (unsigned int)i);
        assert(item != NULL);
        assert(strcmp(item, expected[i]) == 0);
        size_t len = strlen(item);
        if (i > 0) {
            rebuilt[pos++] = ' ';
        }
        memcpy(rebuilt + pos, item, len);
        pos += len;
        rebuilt[pos] = '\0';
    }
    assert(strcmp(rebuilt, joined) == 0);
    assert(glGetStringi(CDH_GL_EXTENSIONS, (unsigned int)num_exts) == NULL);
}

static void test_virgl_unsafe_extra_exts_filtered(void) {
    assert(cdh_is_virgl_unsafe_extra_ext("GL_EXT_multisampled_render_to_texture",
                                         strlen("GL_EXT_multisampled_render_to_texture")) == 1);
    assert(cdh_is_virgl_unsafe_extra_ext("GL_EXT_multisampled_render_to_texture2",
                                         strlen("GL_EXT_multisampled_render_to_texture2")) == 1);
    assert(cdh_is_virgl_unsafe_extra_ext("GL_EXT_shader_framebuffer_fetch",
                                         strlen("GL_EXT_shader_framebuffer_fetch")) == 1);
    assert(cdh_is_virgl_unsafe_extra_ext("GL_EXT_shader_pixel_local_storage",
                                         strlen("GL_EXT_shader_pixel_local_storage")) == 1);
    assert(cdh_is_virgl_unsafe_extra_ext("GL_KHR_blend_equation_advanced",
                                         strlen("GL_KHR_blend_equation_advanced")) == 1);
    assert(cdh_is_virgl_unsafe_extra_ext("GL_QCOM_shader_framebuffer_fetch_noncoherent",
                                         strlen("GL_QCOM_shader_framebuffer_fetch_noncoherent")) == 1);
    assert(cdh_is_virgl_unsafe_extra_ext("GL_QCOM_shader_framebuffer_fetch_rate",
                                         strlen("GL_QCOM_shader_framebuffer_fetch_rate")) == 1);
    assert(cdh_is_virgl_unsafe_extra_ext("GL_ARM_mali_shader_binary",
                                         strlen("GL_ARM_mali_shader_binary")) == 0);
    assert(cdh_is_virgl_unsafe_extra_ext("GL_QCOM_tiled_rendering",
                                         strlen("GL_QCOM_tiled_rendering")) == 0);

    size_t used = 0;
    size_t items_used = 0;
    unsigned int count = 0;
    cdh_ext_ready = 0;
    cdh_ext_count = 0;
    cdh_ext_joined[0] = '\0';
    cdh_append_filtered_extra_exts(
        "GL_ARM_mali_shader_binary,GL_EXT_multisampled_render_to_texture,"
        "GL_EXT_shader_framebuffer_fetch,GL_KHR_blend_equation_advanced,"
        "GL_QCOM_shader_framebuffer_fetch_noncoherent,GL_QCOM_shader_framebuffer_fetch_rate,"
        "GL_QCOM_tiled_rendering",
        &used, &items_used, &count);
    assert(count == 2);
    assert(strcmp(cdh_ext_list[0], "GL_ARM_mali_shader_binary") == 0);
    assert(strcmp(cdh_ext_list[1], "GL_QCOM_tiled_rendering") == 0);
}

static void test_es310_layout_binding_and_yuv_stripped(void) {
    const char *src =
        "#version 310 es\n"
        "layout(binding = 0) uniform sampler2D tex0;\n"
        "layout(std140, binding = 1) uniform Params { vec4 p; };\n"
        "layout(binding = 2, std140) uniform Params2 { vec4 q; };\n"
        "layout(location = 0, yuv) highp out vec4 fragColor;\n"
        "layout(yuv) out vec4 fragColor2;\n"
        "layout(location = 1) highp in vec2 vUv;\n";
    const char *arr[1] = {src};
    cdh_patched_sources_t res;
    cdh_prepare_patched_sources(1, arr, NULL, &res);
    assert(res.patched == 1);
    assert(strstr(res.ptrs[0], "binding") == NULL);
    assert(strstr(res.ptrs[0], "uniform sampler2D tex0;") != NULL);
    assert(strstr(res.ptrs[0], "std140") != NULL);
    assert(strstr(res.ptrs[0], "location = 0") != NULL);
    assert(strstr(res.ptrs[0], "out highp vec4 fragColor;") != NULL);
    assert(strstr(res.ptrs[0], "layout(location = 1) in highp vec2 vUv;") != NULL);
    assert(strstr(res.ptrs[0], "#define __samplerExternal2DY2YEXT sampler2D") != NULL);
    assert(strstr(res.ptrs[0], "#extension GL_EXT_separate_shader_objects : enable\n") != NULL);
    cdh_free_patched_sources(&res);
}

static void test_es310_uniform_location_gather_and_3x3_flatten(void) {
    const char *src =
        "#version 320 es\n"
        "#extension GL_EXT_YUV_target : enable\n"
        "precision highp float;\n"
        "layout(binding = 0) uniform sampler2D uTex;\n"
        "layout(location = 0) uniform highp float uGain;\n"
        "layout(location = 0) highp in vec2 vUv;\n"
        "float helper(in vec4 bayer_3x3[3][3], int c) { return bayer_3x3[1][1].r; }\n"
        "void main() {\n"
        "  vec4 bayer_3x3[3][3];\n"
        "  bayer_3x3[i + 1][j + 1] = textureGather(uTex, vUv);\n"
        "}\n";
    const char *arr[1] = {src};
    cdh_patched_sources_t res;
    cdh_prepare_patched_sources(1, arr, NULL, &res);
    assert(res.patched == 1);
    assert(strstr(res.ptrs[0], "layout(location = 0) uniform") == NULL);
    assert(strstr(res.ptrs[0], "uniform highp float uGain;") != NULL);
    assert(strstr(res.ptrs[0], "layout(location = 0) in highp vec2 vUv;") != NULL);
    assert(strstr(res.ptrs[0], "vec4 bayer_3x3[9]") != NULL);
    assert(strstr(res.ptrs[0], "bayer_3x3[(1)*3+(1)].r") != NULL);
    assert(strstr(res.ptrs[0], "bayer_3x3[(i + 1)*3+(j + 1)]") != NULL);
    // textureGather polyfill 必须位于 #extension 之后
    const char *ext = strstr(res.ptrs[0], "#extension GL_EXT_YUV_target : enable");
    const char *tg = strstr(res.ptrs[0], "highp vec4 textureGather(");
    assert(ext != NULL && tg != NULL && ext < tg);
    cdh_free_patched_sources(&res);
}

static void test_skia_vertex_shader_no_sso_extension(void) {
    // Skia RenderThread 普通顶点着色器含 gl_Position 但不含 gl_PerVertex：
    // 绝不能注入 GL_EXT_separate_shader_objects，否则 VirGL 报 Illegal shader 导致 UI 全黑。
    const char *src =
        "#version 320 es\n"
        "in vec2 position;\n"
        "void main() { gl_Position = vec4(position, 0.0, 1.0); }\n";
    const char *arr[1] = {src};
    cdh_patched_sources_t res;
    cdh_prepare_patched_sources(1, arr, NULL, &res);
    assert(res.patched == 1);
    assert(strstr(res.ptrs[0], "GL_EXT_separate_shader_objects") == NULL);
    cdh_free_patched_sources(&res);
}

static void test_sso_vertex_with_gl_per_vertex_gets_extension(void) {
    // Google Camera rectiface separate vertex shader 显式声明了 gl_PerVertex：必须注入 SSO 扩展。
    const char *chunk0 = "#version 310 es\n";
    const char *chunk1 = "out gl_PerVertex { vec4 gl_Position; };\nvoid main() { gl_Position = vec4(0.0); }\n";
    const char *arr[2] = {chunk0, chunk1};
    cdh_patched_sources_t res;
    cdh_prepare_patched_sources(2, arr, NULL, &res);
    assert(res.patched == 1);
    assert(strstr(res.ptrs[0], "#extension GL_EXT_separate_shader_objects : enable\n") != NULL);
    assert(strstr(res.ptrs[0], "out gl_PerVertex") == NULL);
    cdh_free_patched_sources(&res);
}

static void test_sso_vertex_layout_out_redeclares_gl_per_vertex(void) {
    // rectiface/forward_warp.vert：含 gl_Position 与 layout(location=0) out 但未写 gl_PerVertex，
    // 需同时注入 SSO 扩展与 out gl_PerVertex { highp vec4 gl_Position; };。
    const char *src =
        "#version 310 es\n"
        "layout(location = 0) in vec2 aPos;\n"
        "layout(location = 0) out vec2 vUv;\n"
        "void main() { vUv = aPos; gl_Position = vec4(aPos, 0.0, 1.0); }\n";
    const char *arr[1] = {src};
    cdh_patched_sources_t res;
    cdh_prepare_patched_sources(1, arr, NULL, &res);
    assert(res.patched == 1);
    assert(strstr(res.ptrs[0], "#extension GL_EXT_separate_shader_objects : enable\n") != NULL);
    assert(strstr(res.ptrs[0], "#extension GL_OES_shader_io_blocks : enable\n") != NULL);
    assert(strstr(res.ptrs[0], "out gl_PerVertex { highp vec4 gl_Position; };\n") != NULL);
    cdh_free_patched_sources(&res);
}

static int host_disable_attrib_calls;
static unsigned int host_disable_attrib_last_idx;

static void host_fake_glGetIntegerv(unsigned int pname, int *params) {
    if (pname == CDH_GL_MAX_VERTEX_ATTRIBS && params) {
        *params = 16;
    }
}

static void host_fake_glDisableVertexAttribArray(unsigned int index) {
    host_disable_attrib_calls++;
    host_disable_attrib_last_idx = index;
}

static void test_disable_vertex_attrib_array_clamps_virtual_slots(void) {
    // 模拟宿主 Mesa/VirGL 真实上限 16，但 gpu_id.cfg 为指纹对齐声明 32（如 Mali-G615）：
    // - 0..15 正常透传给底层驱动；
    // - 16..31 为虚拟对齐槽位，静默忽略不透传（避免 Google Maps 触发 GL_INVALID_VALUE 1281）；
    // - >=32 为真实越界，仍透传底层按 OpenGL ES 规范报错。
    cdh_ovr_glGetIntegerv = (void *)&host_fake_glGetIntegerv;
    cdh_ovr_glDisableVertexAttribArray = (void *)&host_fake_glDisableVertexAttribArray;
    cdh_limits_ready = 1;
    cdh_lim_max_vert_attribs = 32;
    cdh_real_max_vert_attribs = 0;
    host_disable_attrib_calls = 0;
    host_disable_attrib_last_idx = 0xFFFFFFFFu;

    int reported = 0;
    glGetIntegerv(CDH_GL_MAX_VERTEX_ATTRIBS, &reported);
    assert(reported == 32);
    assert(cdh_real_max_vert_attribs == 16);

    for (unsigned int i = 0; i < 32; i++) {
        glDisableVertexAttribArray(i);
    }
    assert(host_disable_attrib_calls == 16);
    assert(host_disable_attrib_last_idx == 15);

    // >= reported(32) 仍应转发到底层
    glDisableVertexAttribArray(32);
    assert(host_disable_attrib_calls == 17);
    assert(host_disable_attrib_last_idx == 32);

    // 清理状态，不污染其他用例
    cdh_limits_ready = 0;
    cdh_lim_max_vert_attribs = 0;
    cdh_real_max_vert_attribs = 0;
    cdh_ovr_glGetIntegerv = NULL;
    cdh_ovr_glDisableVertexAttribArray = NULL;
}

int main(void) {
    test_single_chunk_320_with_extension();
    test_explicit_length_array_prevents_truncation();
    test_no_newline_header_chunk();
    test_300_es_untouched();
    test_ext_strip_exact_and_glgetstringi();
    test_virgl_unsafe_extra_exts_filtered();
    test_es310_layout_binding_and_yuv_stripped();
    test_es310_uniform_location_gather_and_3x3_flatten();
    test_skia_vertex_shader_no_sso_extension();
    test_sso_vertex_with_gl_per_vertex_gets_extension();
    test_sso_vertex_layout_out_redeclares_gl_per_vertex();
    test_disable_vertex_attrib_array_clamps_virtual_slots();
    printf("[pass] cdh_gl_strings_test: 12/12 passed\n");
    return 0;
}

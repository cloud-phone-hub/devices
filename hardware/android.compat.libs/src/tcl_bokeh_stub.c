// Copyright (c) 2026 cloud-phone-hub
//
// Pass-through JNI stub (`libtclbokeh.so`) for virtualized TCL UI cameras (`com.tcl.camera`).
// Keeps `yuvData` intact in `beautyFaceImageProcess` / `beautyBokehImageProcess` when no
// face/ISP hardware accelerator is present, preventing zeroed-out black front selfies.

#include <stdint.h>

#define EXPORT __attribute__((visibility("default")))

EXPORT int Java_com_tcl_bokehNative_TclBokeh_getSdkVersionNumber(void* env, void* cls) {
    (void)env; (void)cls;
    return 0x49a23;
}

EXPORT int Java_com_tcl_bokehNative_TclBokeh_getSdkStatus(void* env, void* cls) {
    (void)env; (void)cls;
    return 0;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_setDebugMode(void* env, void* cls, int mode) {
    (void)env; (void)cls; (void)mode;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_sdkInit__Ljava_lang_String_2I(
    void* env, void* cls, void* modelPath, int level) {
    (void)env; (void)cls; (void)modelPath; (void)level;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_sdkInit__Ljava_lang_String_2Ljava_lang_String_2I(
    void* env, void* cls, void* modelPath1, void* modelPath2, int level) {
    (void)env; (void)cls; (void)modelPath1; (void)modelPath2; (void)level;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_sdkRelease(void* env, void* cls) {
    (void)env; (void)cls;
}

EXPORT int Java_com_tcl_bokehNative_TclBokeh_previewInit(
    void* env, void* cls, int a, int b, int c, int d, int e) {
    (void)env; (void)cls; (void)a; (void)b; (void)c; (void)d; (void)e;
    return 0;
}

EXPORT int Java_com_tcl_bokehNative_TclBokeh_previewPreRender(
    void* env, void* cls, int texId, void* matrix, int flag) {
    (void)env; (void)cls; (void)texId; (void)matrix; (void)flag;
    return 0;
}

EXPORT int Java_com_tcl_bokehNative_TclBokeh_previewRender(void* env, void* cls, int texId) {
    (void)env; (void)cls;
    return texId;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_previewRelease(void* env, void* cls) {
    (void)env; (void)cls;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_enableBokehPreview(void* env, void* cls, int en) {
    (void)env; (void)cls; (void)en;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_enableBeautyFacePreview(void* env, void* cls, int en) {
    (void)env; (void)cls; (void)en;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_setPreviewBokehInstensity(void* env, void* cls, float v) {
    (void)env; (void)cls; (void)v;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_setPreviewColorInstensity(void* env, void* cls, float v) {
    (void)env; (void)cls; (void)v;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_setPreviewSmoothParam(void* env, void* cls, int a, float b, float c) {
    (void)env; (void)cls; (void)a; (void)b; (void)c;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_setPreviewBeatyFaceShader(
    void* env, void* cls, void* s1, void* s2, void* s3, void* s4) {
    (void)env; (void)cls; (void)s1; (void)s2; (void)s3; (void)s4;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_onPreviewData(void* env, void* cls, void* data) {
    (void)env; (void)cls; (void)data;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_onPreviewData___3BIII(
    void* env, void* cls, void* data, int w, int h, int rot) {
    (void)env; (void)cls; (void)data; (void)w; (void)h; (void)rot;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_onPreviewData___3BIIIII(
    void* env, void* cls, void* data, int w, int h, int s, int rot, int fmt) {
    (void)env; (void)cls; (void)data; (void)w; (void)h; (void)s; (void)rot; (void)fmt;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_initBeautyFacePicture(
    void* env, void* cls, void* s1, void* s2, void* s3, void* s4) {
    (void)env; (void)cls; (void)s1; (void)s2; (void)s3; (void)s4;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_beautyFacePictureRelease(void* env, void* cls) {
    (void)env; (void)cls;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_beautyFaceImageProcess(void* env, void* cls, void* yuvData) {
    (void)env; (void)cls; (void)yuvData;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_beautyFaceNv12Picture(void* env, void* cls, void* yuvData) {
    (void)env; (void)cls; (void)yuvData;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_beautyFaceNv21Picture(void* env, void* cls, void* yuvData) {
    (void)env; (void)cls; (void)yuvData;
}

EXPORT int Java_com_tcl_bokehNative_TclBokeh_beautyBokehImageProcess(void* env, void* cls, void* yuvData) {
    (void)env; (void)cls; (void)yuvData;
    return 0;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_beautyBokehNv21Picture(void* env, void* cls, void* yuvData) {
    (void)env; (void)cls; (void)yuvData;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_bokehImageProcess(void* env, void* cls, void* yuvData) {
    (void)env; (void)cls; (void)yuvData;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_bokehNv21Picture(void* env, void* cls, void* yuvData) {
    (void)env; (void)cls; (void)yuvData;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_bokehRgbaPicture(void* env, void* cls, void* rgbaData) {
    (void)env; (void)cls; (void)rgbaData;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_cardPhoto(void* env, void* cls, void* rgbaData) {
    (void)env; (void)cls; (void)rgbaData;
}

EXPORT void Java_com_tcl_bokehNative_TclBokeh_runTest(void* env, void* cls) {
    (void)env; (void)cls;
}

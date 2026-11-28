// Copyright (c) 2026 cloud-phone-hub
//
// Self-contained TCL UI 8.0 TctCamera APM engine (`libtctcameraalgo.so`) for
// virtualized TCL / Alcatel cameras (`com.tcl.camera`).
//
// Loaded via `android_get_exported_namespace("sphal")` + `android_dlopen_ext`
// by `/system_ext/lib64/libtctcameraalgo_jni.tct.so` when `debug.vendor.camera.ns=sphal`
// and `ITctCameraAlgoService/default` is not stubbed in VINTF.

#include <android/hardware_buffer.h>
#include <android/log.h>
#include <dlfcn.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <vector>

#define LOG_TAG "CDH_TCL_ALGO"
#define ALOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define ALOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)

namespace {

// Matches libcamera_metadata's camera_metadata_ro_entry_t layout on LP64.
struct CameraMetadataRoEntry {
    uint32_t tag;
    uint8_t type;
    uint8_t reserved[3];
    size_t count;
    union {
        const uint8_t* u8;
        const int32_t* i32;
        const float* f;
        const int64_t* i64;
        const double* d;
    } data;
};

using FindMetadataEntryFn = int (*)(const void* src, uint32_t tag, CameraMetadataRoEntry* entry);

constexpr uint32_t kAndroidJpegOrientationTag = (7u << 16) | 3u;  // ANDROID_JPEG_ORIENTATION (0x70003)
constexpr uint32_t kAndroidJpegQualityTag = (7u << 16) | 4u;      // ANDROID_JPEG_QUALITY (0x70004)

int queryMetadataInt32(const void* meta, uint32_t tag, int defaultVal) {
    if (!meta) return defaultVal;
    static FindMetadataEntryFn fn = reinterpret_cast<FindMetadataEntryFn>(
        dlsym(RTLD_DEFAULT, "find_camera_metadata_entry"));
    if (!fn) return defaultVal;
    CameraMetadataRoEntry entry{};
    if (fn(meta, tag, &entry) == 0 && entry.count > 0) {
        if (entry.type == 1 && entry.data.i32) {  // TYPE_INT32
            return entry.data.i32[0];
        }
        if (entry.type == 0 && entry.data.u8) {   // TYPE_BYTE
            return static_cast<int>(entry.data.u8[0]);
        }
    }
    return defaultVal;
}

struct I420Frame {
    int width = 0;
    int height = 0;
    int rotation = 0;
    int quality = 92;
    std::vector<uint8_t> y;
    std::vector<uint8_t> u;
    std::vector<uint8_t> v;
};

std::mutex g_mu;
I420Frame g_last_frame;
std::vector<uint8_t> g_jpeg_ring[4];
uint32_t g_ring_idx = 0;
std::atomic<int> g_last_camera_id{0};

void fillFallbackColorBars(int w, int h, I420Frame* out) {
    w = (w > 16) ? (w & ~1) : 1280;
    h = (h > 16) ? (h & ~1) : 960;
    out->width = w;
    out->height = h;
    out->y.resize(static_cast<size_t>(w) * h);
    int cw = w / 2;
    int ch = h / 2;
    out->u.resize(static_cast<size_t>(cw) * ch);
    out->v.resize(static_cast<size_t>(cw) * ch);

    // 8 standard SMPTE color bars in BT.601 YCbCr.
    static constexpr uint8_t kBars[8][3] = {
        {235, 128, 128},  // White
        {210,  16, 146},  // Yellow
        {170, 166,  16},  // Cyan
        {145,  54,  34},  // Green
        {106, 202, 222},  // Magenta
        { 81,  90, 240},  // Red
        { 41, 240, 110},  // Blue
        { 16, 128, 128},  // Black
    };
    for (int r = 0; r < h; ++r) {
        uint8_t* yRow = out->y.data() + static_cast<size_t>(r) * w;
        for (int c = 0; c < w; ++c) {
            int bar = (c * 8) / w;
            yRow[c] = kBars[bar & 7][0];
        }
    }
    for (int r = 0; r < ch; ++r) {
        uint8_t* uRow = out->u.data() + static_cast<size_t>(r) * cw;
        uint8_t* vRow = out->v.data() + static_cast<size_t>(r) * cw;
        for (int c = 0; c < cw; ++c) {
            int bar = (c * 8) / cw;
            uRow[c] = kBars[bar & 7][1];
            vRow[c] = kBars[bar & 7][2];
        }
    }
}

bool extractI420FromHardwareBuffer(AHardwareBuffer* ahb, I420Frame* out) {
    if (!ahb || !out) return false;
    AHardwareBuffer_Desc desc{};
    AHardwareBuffer_describe(ahb, &desc);
    int w = static_cast<int>(desc.width) & ~1;
    int h = static_cast<int>(desc.height) & ~1;
    if (w <= 0 || h <= 0) return false;

    AHardwareBuffer_Planes planes{};
    int rc = AHardwareBuffer_lockPlanes(
        ahb, AHARDWAREBUFFER_USAGE_CPU_READ_OFTEN, -1, nullptr, &planes);
    if (rc == 0) {
        if (planes.planeCount >= 3 &&
            planes.planes[0].data && planes.planes[1].data && planes.planes[2].data) {
            out->width = w;
            out->height = h;
            out->y.resize(static_cast<size_t>(w) * h);
            int cw = w / 2;
            int ch = h / 2;
            out->u.resize(static_cast<size_t>(cw) * ch);
            out->v.resize(static_cast<size_t>(cw) * ch);

            const auto* ySrc = static_cast<const uint8_t*>(planes.planes[0].data);
            uint32_t yRowStride = planes.planes[0].rowStride;
            uint32_t yPixStride = planes.planes[0].pixelStride ? planes.planes[0].pixelStride : 1;
            for (int r = 0; r < h; ++r) {
                const uint8_t* row = ySrc + static_cast<size_t>(r) * yRowStride;
                uint8_t* dst = out->y.data() + static_cast<size_t>(r) * w;
                if (yPixStride == 1) {
                    std::memcpy(dst, row, static_cast<size_t>(w));
                } else {
                    for (int c = 0; c < w; ++c) dst[c] = row[c * yPixStride];
                }
            }

            const auto* uSrc = static_cast<const uint8_t*>(planes.planes[1].data);
            const auto* vSrc = static_cast<const uint8_t*>(planes.planes[2].data);
            uint32_t uRowStride = planes.planes[1].rowStride;
            uint32_t vRowStride = planes.planes[2].rowStride;
            uint32_t uPixStride = planes.planes[1].pixelStride ? planes.planes[1].pixelStride : 1;
            uint32_t vPixStride = planes.planes[2].pixelStride ? planes.planes[2].pixelStride : 1;
            for (int r = 0; r < ch; ++r) {
                const uint8_t* uRow = uSrc + static_cast<size_t>(r) * uRowStride;
                const uint8_t* vRow = vSrc + static_cast<size_t>(r) * vRowStride;
                uint8_t* uDst = out->u.data() + static_cast<size_t>(r) * cw;
                uint8_t* vDst = out->v.data() + static_cast<size_t>(r) * cw;
                for (int c = 0; c < cw; ++c) {
                    uDst[c] = uRow[c * uPixStride];
                    vDst[c] = vRow[c * vPixStride];
                }
            }
            AHardwareBuffer_unlock(ahb, nullptr);
            return true;
        }
        AHardwareBuffer_unlock(ahb, nullptr);
    }

    void* raw = nullptr;
    if (AHardwareBuffer_lock(ahb, AHARDWAREBUFFER_USAGE_CPU_READ_OFTEN, -1, nullptr, &raw) == 0 && raw) {
        int stride = (desc.stride > 0) ? static_cast<int>(desc.stride) : w;
        out->width = w;
        out->height = h;
        out->y.resize(static_cast<size_t>(w) * h);
        int cw = w / 2;
        int ch = h / 2;
        out->u.resize(static_cast<size_t>(cw) * ch);
        out->v.resize(static_cast<size_t>(cw) * ch);

        const auto* base = static_cast<const uint8_t*>(raw);
        for (int r = 0; r < h; ++r) {
            std::memcpy(out->y.data() + static_cast<size_t>(r) * w,
                        base + static_cast<size_t>(r) * stride, static_cast<size_t>(w));
        }
        const uint8_t* uvBase = base + static_cast<size_t>(stride) * h;
        for (int r = 0; r < ch; ++r) {
            const uint8_t* uvRow = uvBase + static_cast<size_t>(r) * stride;
            for (int c = 0; c < cw; ++c) {
                out->u[static_cast<size_t>(r) * cw + c] = uvRow[c * 2];
                out->v[static_cast<size_t>(r) * cw + c] = uvRow[c * 2 + 1];
            }
        }
        AHardwareBuffer_unlock(ahb, nullptr);
        return true;
    }
    return false;
}

void extractI420FromNV21(const uint8_t* nv21, int w, int h, int stride, I420Frame* out) {
    w &= ~1;
    h &= ~1;
    if (!nv21 || w <= 0 || h <= 0) {
        fillFallbackColorBars(1280, 960, out);
        return;
    }
    if (stride < w) stride = w;
    out->width = w;
    out->height = h;
    out->y.resize(static_cast<size_t>(w) * h);
    int cw = w / 2;
    int ch = h / 2;
    out->u.resize(static_cast<size_t>(cw) * ch);
    out->v.resize(static_cast<size_t>(cw) * ch);
    for (int r = 0; r < h; ++r) {
        std::memcpy(out->y.data() + static_cast<size_t>(r) * w,
                    nv21 + static_cast<size_t>(r) * stride, static_cast<size_t>(w));
    }
    const uint8_t* vuBase = nv21 + static_cast<size_t>(stride) * h;
    for (int r = 0; r < ch; ++r) {
        const uint8_t* vuRow = vuBase + static_cast<size_t>(r) * stride;
        for (int c = 0; c < cw; ++c) {
            out->v[static_cast<size_t>(r) * cw + c] = vuRow[c * 2];
            out->u[static_cast<size_t>(r) * cw + c] = vuRow[c * 2 + 1];
        }
    }
}

namespace jpeg {

constexpr uint8_t kZigZag[64] = {
    0,  1,  5,  6,  14, 15, 27, 28,
    2,  4,  7,  13, 16, 26, 29, 42,
    3,  8,  12, 17, 25, 30, 41, 43,
    9,  11, 18, 24, 31, 40, 44, 53,
    10, 19, 23, 32, 39, 45, 52, 54,
    20, 22, 33, 38, 46, 51, 55, 60,
    21, 34, 37, 47, 50, 56, 59, 61,
    35, 36, 48, 49, 57, 58, 62, 63
};

constexpr uint8_t kStdLumQuant[64] = {
    16, 11, 10, 16, 24,  40,  51,  61,
    12, 12, 14, 19, 26,  58,  60,  55,
    14, 13, 16, 24, 40,  57,  69,  56,
    14, 17, 22, 29, 51,  87,  80,  62,
    18, 22, 37, 56, 68,  109, 103, 77,
    24, 35, 55, 64, 81,  104, 113, 92,
    49, 64, 78, 87, 103, 121, 120, 101,
    72, 92, 95, 98, 112, 100, 103, 99
};

constexpr uint8_t kStdChromQuant[64] = {
    17, 18, 24, 47, 99, 99, 99, 99,
    18, 21, 26, 66, 99, 99, 99, 99,
    24, 26, 56, 99, 99, 99, 99, 99,
    47, 66, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99
};

constexpr uint8_t kBitsDcLum[17]   = {0, 0, 1, 5, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0};
constexpr uint8_t kValDcLum[12]    = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
constexpr uint8_t kBitsDcChrom[17] = {0, 0, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0};
constexpr uint8_t kValDcChrom[12]  = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};

constexpr uint8_t kBitsAcLum[17] = {0, 0, 2, 1, 3, 3, 2, 4, 3, 5, 5, 4, 4, 0, 0, 1, 0x7d};
constexpr uint8_t kValAcLum[162] = {
    0x01, 0x02, 0x03, 0x00, 0x04, 0x11, 0x05, 0x12, 0x21, 0x31, 0x41, 0x06, 0x13, 0x51, 0x61, 0x07,
    0x22, 0x71, 0x14, 0x32, 0x81, 0x91, 0xa1, 0x08, 0x23, 0x42, 0xb1, 0xc1, 0x15, 0x52, 0xd1, 0xf0,
    0x24, 0x33, 0x62, 0x72, 0x82, 0x09, 0x0a, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x25, 0x26, 0x27, 0x28,
    0x29, 0x2a, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49,
    0x4a, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5a, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69,
    0x6a, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7a, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89,
    0x8a, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7,
    0xa8, 0xa9, 0xaa, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xb9, 0xba, 0xc2, 0xc3, 0xc4, 0xc5,
    0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xd2, 0xd3, 0xd4, 0xd5, 0xd6, 0xd7, 0xd8, 0xd9, 0xda, 0xe1, 0xe2,
    0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9, 0xea, 0xf1, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7, 0xf8,
    0xf9, 0xfa
};

constexpr uint8_t kBitsAcChrom[17] = {0, 0, 2, 1, 2, 4, 4, 3, 4, 7, 5, 4, 4, 0, 1, 2, 0x77};
constexpr uint8_t kValAcChrom[162] = {
    0x00, 0x01, 0x02, 0x03, 0x11, 0x04, 0x05, 0x21, 0x31, 0x06, 0x12, 0x41, 0x51, 0x07, 0x61, 0x71,
    0x13, 0x22, 0x32, 0x81, 0x08, 0x14, 0x42, 0x91, 0xa1, 0xb1, 0xc1, 0x09, 0x23, 0x33, 0x52, 0xf0,
    0x15, 0x62, 0x72, 0xd1, 0x0a, 0x16, 0x24, 0x34, 0xe1, 0x25, 0xf1, 0x17, 0x18, 0x19, 0x1a, 0x26,
    0x27, 0x28, 0x29, 0x2a, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48,
    0x49, 0x4a, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5a, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68,
    0x69, 0x6a, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7a, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87,
    0x88, 0x89, 0x8a, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0xa2, 0xa3, 0xa4, 0xa5,
    0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xb9, 0xba, 0xc2, 0xc3,
    0xc4, 0xc5, 0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xd2, 0xd3, 0xd4, 0xd5, 0xd6, 0xd7, 0xd8, 0xd9, 0xda,
    0xe2, 0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9, 0xea, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7, 0xf8,
    0xf9, 0xfa
};

struct HuffCode {
    uint16_t code = 0;
    uint8_t len = 0;
};

void buildHuffTable(const uint8_t bits[17], const uint8_t* vals, HuffCode out[256]) {
    std::memset(out, 0, sizeof(HuffCode) * 256);
    uint16_t code = 0;
    int k = 0;
    for (int len = 1; len <= 16; ++len) {
        for (int i = 0; i < bits[len]; ++i) {
            uint8_t sym = vals[k++];
            out[sym].code = code++;
            out[sym].len = static_cast<uint8_t>(len);
        }
        code <<= 1;
    }
}

void fdct8x8(float block[64]) {
    for (int i = 0; i < 8; ++i) {
        float* row = block + i * 8;
        float tmp0 = row[0] + row[7], tmp7 = row[0] - row[7];
        float tmp1 = row[1] + row[6], tmp6 = row[1] - row[6];
        float tmp2 = row[2] + row[5], tmp5 = row[2] - row[5];
        float tmp3 = row[3] + row[4], tmp4 = row[3] - row[4];
        float tmp10 = tmp0 + tmp3, tmp13 = tmp0 - tmp3;
        float tmp11 = tmp1 + tmp2, tmp12 = tmp1 - tmp2;
        row[0] = tmp10 + tmp11;
        row[4] = tmp10 - tmp11;
        float z1 = (tmp12 + tmp13) * 0.707106781f;
        row[2] = tmp13 + z1;
        row[6] = tmp13 - z1;
        tmp10 = tmp4 + tmp5;
        tmp11 = tmp5 + tmp6;
        tmp12 = tmp6 + tmp7;
        float z5 = (tmp10 - tmp12) * 0.382683433f;
        float z2 = 0.541196100f * tmp10 + z5;
        float z4 = 1.306562965f * tmp12 + z5;
        float z3 = tmp11 * 0.707106781f;
        float z11 = tmp7 + z3, z13 = tmp7 - z3;
        row[5] = z13 + z2;
        row[3] = z13 - z2;
        row[1] = z11 + z4;
        row[7] = z11 - z4;
    }
    for (int i = 0; i < 8; ++i) {
        float* col = block + i;
        float tmp0 = col[0 * 8] + col[7 * 8], tmp7 = col[0 * 8] - col[7 * 8];
        float tmp1 = col[1 * 8] + col[6 * 8], tmp6 = col[1 * 8] - col[6 * 8];
        float tmp2 = col[2 * 8] + col[5 * 8], tmp5 = col[2 * 8] - col[5 * 8];
        float tmp3 = col[3 * 8] + col[4 * 8], tmp4 = col[3 * 8] - col[4 * 8];
        float tmp10 = tmp0 + tmp3, tmp13 = tmp0 - tmp3;
        float tmp11 = tmp1 + tmp2, tmp12 = tmp1 - tmp2;
        col[0 * 8] = tmp10 + tmp11;
        col[4 * 8] = tmp10 - tmp11;
        float z1 = (tmp12 + tmp13) * 0.707106781f;
        col[2 * 8] = tmp13 + z1;
        col[6 * 8] = tmp13 - z1;
        tmp10 = tmp4 + tmp5;
        tmp11 = tmp5 + tmp6;
        tmp12 = tmp6 + tmp7;
        float z5 = (tmp10 - tmp12) * 0.382683433f;
        float z2 = 0.541196100f * tmp10 + z5;
        float z4 = 1.306562965f * tmp12 + z5;
        float z3 = tmp11 * 0.707106781f;
        float z11 = tmp7 + z3, z13 = tmp7 - z3;
        col[5 * 8] = z13 + z2;
        col[3 * 8] = z13 - z2;
        col[1 * 8] = z11 + z4;
        col[7 * 8] = z11 - z4;
    }
}

class BitWriter {
public:
    explicit BitWriter(std::vector<uint8_t>& out) : out_(out) {}
    void putByte(uint8_t b) { out_.push_back(b); }
    void putWord(uint16_t w) {
        out_.push_back(static_cast<uint8_t>(w >> 8));
        out_.push_back(static_cast<uint8_t>(w & 0xff));
    }
    void putBits(uint16_t bits, uint8_t len) {
        if (len == 0) return;
        bitBuf_ = (bitBuf_ << len) | (bits & ((1u << len) - 1u));
        bitCount_ += len;
        while (bitCount_ >= 8) {
            bitCount_ -= 8;
            uint8_t b = static_cast<uint8_t>((bitBuf_ >> bitCount_) & 0xffu);
            out_.push_back(b);
            if (b == 0xff) out_.push_back(0x00);
        }
    }
    void flushBits() {
        if (bitCount_ > 0) {
            putBits(0x7f, static_cast<uint8_t>(8 - bitCount_));
            bitCount_ = 0;
            bitBuf_ = 0;
        }
    }

private:
    std::vector<uint8_t>& out_;
    uint32_t bitBuf_ = 0;
    int bitCount_ = 0;
};

inline int bitCategory(int v) {
    int a = (v < 0) ? -v : v;
    int n = 0;
    while (a > 0) {
        a >>= 1;
        ++n;
    }
    return n;
}

void encodeBlock(BitWriter& bw, float block[64], const float fdtbl[64], int& lastDC,
                 const HuffCode dcHuff[256], const HuffCode acHuff[256]) {
    fdct8x8(block);
    int zz[64];
    for (int i = 0; i < 64; ++i) {
        zz[kZigZag[i]] = static_cast<int>(std::lrintf(block[i] * fdtbl[i]));
    }
    int diff = zz[0] - lastDC;
    lastDC = zz[0];
    if (diff == 0) {
        bw.putBits(dcHuff[0].code, dcHuff[0].len);
    } else {
        int cat = bitCategory(diff);
        bw.putBits(dcHuff[cat].code, dcHuff[cat].len);
        uint16_t mag = static_cast<uint16_t>((diff > 0) ? diff : (diff + (1 << cat) - 1));
        bw.putBits(mag, static_cast<uint8_t>(cat));
    }
    int end0pos = 63;
    while (end0pos > 0 && zz[end0pos] == 0) --end0pos;
    if (end0pos == 0) {
        bw.putBits(acHuff[0x00].code, acHuff[0x00].len);
        return;
    }
    for (int i = 1; i <= end0pos; ++i) {
        int startpos = i;
        while (zz[i] == 0 && i <= end0pos) ++i;
        int nrzeroes = i - startpos;
        while (nrzeroes >= 16) {
            bw.putBits(acHuff[0xf0].code, acHuff[0xf0].len);
            nrzeroes -= 16;
        }
        int val = zz[i];
        int cat = bitCategory(val);
        uint8_t sym = static_cast<uint8_t>((nrzeroes << 4) | cat);
        bw.putBits(acHuff[sym].code, acHuff[sym].len);
        uint16_t mag = static_cast<uint16_t>((val > 0) ? val : (val + (1 << cat) - 1));
        bw.putBits(mag, static_cast<uint8_t>(cat));
    }
    if (end0pos < 63) {
        bw.putBits(acHuff[0x00].code, acHuff[0x00].len);
    }
}

inline void mapToSource(int ox, int oy, int srcW, int srcH, int rot, int& sx, int& sy) {
    switch (rot) {
        case 90:
            sx = oy;
            sy = srcH - 1 - ox;
            break;
        case 180:
            sx = srcW - 1 - ox;
            sy = srcH - 1 - oy;
            break;
        case 270:
            sx = srcW - 1 - oy;
            sy = ox;
            break;
        default:
            sx = ox;
            sy = oy;
            break;
    }
    sx = std::clamp(sx, 0, srcW - 1);
    sy = std::clamp(sy, 0, srcH - 1);
}

void encodeI420ToJpeg(const I420Frame& frame, std::vector<uint8_t>* out, int* outW, int* outH) {
    int srcW = frame.width;
    int srcH = frame.height;
    int rot = ((frame.rotation % 360) + 360) % 360;
    if (rot != 90 && rot != 180 && rot != 270) rot = 0;

    int dstW = (rot == 90 || rot == 270) ? srcH : srcW;
    int dstH = (rot == 90 || rot == 270) ? srcW : srcH;
    if (outW) *outW = dstW;
    if (outH) *outH = dstH;

    int q = std::clamp(frame.quality, 1, 100);
    int scale = (q < 50) ? (5000 / q) : (200 - q * 2);

    uint8_t qLum[64], qChrom[64];
    for (int i = 0; i < 64; ++i) {
        int l = (static_cast<int>(kStdLumQuant[i]) * scale + 50) / 100;
        int c = (static_cast<int>(kStdChromQuant[i]) * scale + 50) / 100;
        qLum[kZigZag[i]] = static_cast<uint8_t>(std::clamp(l, 1, 255));
        qChrom[kZigZag[i]] = static_cast<uint8_t>(std::clamp(c, 1, 255));
    }

    constexpr float kAanScale[8] = {
        1.0f, 1.387039845f, 1.306562965f, 1.175875602f,
        1.0f, 0.785694958f, 0.541196100f, 0.275899379f
    };
    float fdLum[64], fdChrom[64];
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            int idx = r * 8 + c;
            float denom = kAanScale[r] * kAanScale[c] * 8.0f;
            fdLum[idx] = 1.0f / (static_cast<float>(qLum[kZigZag[idx]]) * denom);
            fdChrom[idx] = 1.0f / (static_cast<float>(qChrom[kZigZag[idx]]) * denom);
        }
    }

    HuffCode dcLum[256], acLum[256], dcChrom[256], acChrom[256];
    buildHuffTable(kBitsDcLum, kValDcLum, dcLum);
    buildHuffTable(kBitsAcLum, kValAcLum, acLum);
    buildHuffTable(kBitsDcChrom, kValDcChrom, dcChrom);
    buildHuffTable(kBitsAcChrom, kValAcChrom, acChrom);

    out->clear();
    out->reserve(static_cast<size_t>(dstW) * dstH / 4 + 1024);
    BitWriter bw(*out);

    bw.putWord(0xFFD8);
    bw.putWord(0xFFE0);
    bw.putWord(16);
    const uint8_t jfif[14] = {'J', 'F', 'I', 'F', 0, 1, 1, 0, 0, 1, 0, 1, 0, 0};
    for (uint8_t b : jfif) bw.putByte(b);

    bw.putWord(0xFFDB);
    bw.putWord(2 + 65 + 65);
    bw.putByte(0x00);
    for (int i = 0; i < 64; ++i) bw.putByte(qLum[i]);
    bw.putByte(0x01);
    for (int i = 0; i < 64; ++i) bw.putByte(qChrom[i]);

    bw.putWord(0xFFC0);
    bw.putWord(17);
    bw.putByte(8);
    bw.putWord(static_cast<uint16_t>(dstH));
    bw.putWord(static_cast<uint16_t>(dstW));
    bw.putByte(3);
    bw.putByte(1); bw.putByte(0x22); bw.putByte(0);
    bw.putByte(2); bw.putByte(0x11); bw.putByte(1);
    bw.putByte(3); bw.putByte(0x11); bw.putByte(1);

    bw.putWord(0xFFC4);
    bw.putWord(2 + (1 + 16 + 12) + (1 + 16 + 162) + (1 + 16 + 12) + (1 + 16 + 162));
    auto writeHuff = [&](uint8_t tcTh, const uint8_t bits[17], const uint8_t* vals, int nvals) {
        bw.putByte(tcTh);
        for (int i = 1; i <= 16; ++i) bw.putByte(bits[i]);
        for (int i = 0; i < nvals; ++i) bw.putByte(vals[i]);
    };
    writeHuff(0x00, kBitsDcLum, kValDcLum, 12);
    writeHuff(0x10, kBitsAcLum, kValAcLum, 162);
    writeHuff(0x01, kBitsDcChrom, kValDcChrom, 12);
    writeHuff(0x11, kBitsAcChrom, kValAcChrom, 162);

    bw.putWord(0xFFDA);
    bw.putWord(12);
    bw.putByte(3);
    bw.putByte(1); bw.putByte(0x00);
    bw.putByte(2); bw.putByte(0x11);
    bw.putByte(3); bw.putByte(0x11);
    bw.putByte(0);
    bw.putByte(63);
    bw.putByte(0);

    int dcY = 0, dcU = 0, dcV = 0;
    int srcCW = srcW / 2;
    const uint8_t* yData = frame.y.data();
    const uint8_t* uData = frame.u.data();
    const uint8_t* vData = frame.v.data();
    float blkY00[64], blkY01[64], blkY10[64], blkY11[64], blkU[64], blkV[64];

    for (int mcuY = 0; mcuY < dstH; mcuY += 16) {
        for (int mcuX = 0; mcuX < dstW; mcuX += 16) {
            for (int r = 0; r < 16; ++r) {
                int oy = std::min(mcuY + r, dstH - 1);
                for (int c = 0; c < 16; ++c) {
                    int ox = std::min(mcuX + c, dstW - 1);
                    int sx, sy;
                    mapToSource(ox, oy, srcW, srcH, rot, sx, sy);
                    float yVal = static_cast<float>(yData[static_cast<size_t>(sy) * srcW + sx]) - 128.0f;
                    int subIdx = (r & 7) * 8 + (c & 7);
                    if (r < 8) {
                        if (c < 8) blkY00[subIdx] = yVal;
                        else       blkY01[subIdx] = yVal;
                    } else {
                        if (c < 8) blkY10[subIdx] = yVal;
                        else       blkY11[subIdx] = yVal;
                    }
                    if ((r & 1) == 0 && (c & 1) == 0) {
                        int cIdx = (r >> 1) * 8 + (c >> 1);
                        size_t uvOff = static_cast<size_t>(sy >> 1) * srcCW + (sx >> 1);
                        blkU[cIdx] = static_cast<float>(uData[uvOff]) - 128.0f;
                        blkV[cIdx] = static_cast<float>(vData[uvOff]) - 128.0f;
                    }
                }
            }
            encodeBlock(bw, blkY00, fdLum, dcY, dcLum, acLum);
            encodeBlock(bw, blkY01, fdLum, dcY, dcLum, acLum);
            encodeBlock(bw, blkY10, fdLum, dcY, dcLum, acLum);
            encodeBlock(bw, blkY11, fdLum, dcY, dcLum, acLum);
            encodeBlock(bw, blkU, fdChrom, dcU, dcChrom, acChrom);
            encodeBlock(bw, blkV, fdChrom, dcV, dcChrom, acChrom);
        }
    }

    bw.flushBits();
    bw.putWord(0xFFD9);
}

}  // namespace jpeg

// ABI layout of [sp + 0xd0] passed in x7 to `tctApmProcess` by `libtctcameraalgo_jni.tct.so`.
struct TctProcessOut {
    const uint8_t* jpegData;   // +0x00
    uint32_t jpegSize;         // +0x08
    uint32_t reserved0C;       // +0x0c
    uint32_t width;            // +0x10
    uint32_t height;           // +0x14
    uint32_t stride;           // +0x18
    uint32_t reserved1C;       // +0x1c
    void* graphicBufferSp;     // +0x20 (must remain nullptr for non-GraphicBuffer path)
};

bool mallocFromVector(const std::vector<uint8_t>& vec, uint8_t** outBuf, uint32_t* outSize) {
    if (!outBuf || !outSize || vec.empty()) return false;
    auto* buf = static_cast<uint8_t*>(std::malloc(vec.size()));
    if (!buf) return false;
    std::memcpy(buf, vec.data(), vec.size());
    *outBuf = buf;
    *outSize = static_cast<uint32_t>(vec.size());
    return true;
}

}  // namespace

extern "C" {

__attribute__((visibility("default")))
int tctApmInit(int scene, int cameraId, const void* /*characteristicsMeta*/, void* /*outInfo*/) {
    g_last_camera_id.store(cameraId, std::memory_order_relaxed);
    ALOGI("tctApmInit: scene=%d cameraId=%d", scene, cameraId);
    return 0;
}

__attribute__((visibility("default")))
int tctApmUninit(int /*scene*/, int /*cameraId*/) {
    std::lock_guard<std::mutex> lk(g_mu);
    g_last_frame = I420Frame{};
    return 0;
}

__attribute__((visibility("default")))
int tctApmDrainAllImages() {
    std::lock_guard<std::mutex> lk(g_mu);
    g_last_frame = I420Frame{};
    return 0;
}

__attribute__((visibility("default")))
int tctApmAddImageInfo(AHardwareBuffer* hwBuf, const void* captureMeta) {
    I420Frame frame;
    frame.rotation = queryMetadataInt32(captureMeta, kAndroidJpegOrientationTag, 0);
    frame.quality = queryMetadataInt32(captureMeta, kAndroidJpegQualityTag, 92);
    if (!extractI420FromHardwareBuffer(hwBuf, &frame)) {
        fillFallbackColorBars(1280, 960, &frame);
        ALOGW("tctApmAddImageInfo: fallback color bars %dx%d", frame.width, frame.height);
    } else {
        ALOGI("tctApmAddImageInfo: captured I420 %dx%d rot=%d q=%d",
              frame.width, frame.height, frame.rotation, frame.quality);
    }
    std::lock_guard<std::mutex> lk(g_mu);
    g_last_frame = std::move(frame);
    return 0;
}

__attribute__((visibility("default")))
int tctApmAddDualCameraImageInfo(AHardwareBuffer* mainBuf, AHardwareBuffer* /*subBuf*/, const void* captureMeta) {
    return tctApmAddImageInfo(mainBuf, captureMeta);
}

__attribute__((visibility("default")))
int tctApmAddDualCameraImageInfoV2(AHardwareBuffer* mainBuf, AHardwareBuffer* /*subBuf*/,
                                   const void* mainMeta, const void* /*subMeta*/) {
    return tctApmAddImageInfo(mainBuf, mainMeta);
}

void packI420ToNV21(const I420Frame& frame, std::vector<uint8_t>* out) {
    int w = frame.width & ~1;
    int h = frame.height & ~1;
    size_t ySize = static_cast<size_t>(w) * h;
    size_t chromaPairs = static_cast<size_t>(w / 2) * (h / 2);
    out->resize(ySize + chromaPairs * 2);
    std::memcpy(out->data(), frame.y.data(), ySize);
    uint8_t* vuDst = out->data() + ySize;
    const uint8_t* uSrc = frame.u.data();
    const uint8_t* vSrc = frame.v.data();
    for (size_t i = 0; i < chromaPairs; ++i) {
        vuDst[i * 2] = vSrc[i];
        vuDst[i * 2 + 1] = uSrc[i];
    }
}

__attribute__((visibility("default")))
int tctApmProcess(int scene, int cameraId, const int* /*algoFlags*/, int /*iso*/,
                  int needEncode, int targetW, int targetH, void* outPtr) {
    if (!outPtr) return -1;
    std::lock_guard<std::mutex> lk(g_mu);
    if (g_last_frame.width <= 0 || g_last_frame.height <= 0 || g_last_frame.y.empty()) {
        fillFallbackColorBars(targetW > 0 ? targetW : 1280, targetH > 0 ? targetH : 960, &g_last_frame);
    }
    std::vector<uint8_t>& dst = g_jpeg_ring[g_ring_idx++ & 3u];
    auto* out = static_cast<TctProcessOut*>(outPtr);
    if (needEncode == 0) {
        int w = g_last_frame.width & ~1;
        int h = g_last_frame.height & ~1;
        packI420ToNV21(g_last_frame, &dst);
        out->jpegData = dst.data();
        out->jpegSize = static_cast<uint32_t>(dst.size());
        out->width = static_cast<uint32_t>(w);
        out->height = static_cast<uint32_t>(h);
        out->stride = static_cast<uint32_t>(w);
        out->graphicBufferSp = nullptr;
        ALOGI("tctApmProcess: scene=%d cam=%d raw NV21 %dx%d (%u bytes)",
              scene, cameraId, w, h, out->jpegSize);
        return 0;
    }

    int encW = 0, encH = 0;
    jpeg::encodeI420ToJpeg(g_last_frame, &dst, &encW, &encH);

    out->jpegData = dst.data();
    out->jpegSize = static_cast<uint32_t>(dst.size());
    out->width = static_cast<uint32_t>(encW);
    out->height = static_cast<uint32_t>(encH);
    out->stride = static_cast<uint32_t>(encW);
    out->graphicBufferSp = nullptr;

    ALOGI("tctApmProcess: scene=%d cam=%d encoded %dx%d (%u bytes)",
          scene, cameraId, encW, encH, out->jpegSize);
    return 0;
}

__attribute__((visibility("default")))
int tctApmJpegEncode(const uint8_t* yuv, uint32_t width, uint32_t height, uint32_t stride,
                     const void* meta, uint8_t** outBuf, uint32_t* outSize) {
    I420Frame frame;
    frame.rotation = queryMetadataInt32(meta, kAndroidJpegOrientationTag, 0);
    frame.quality = queryMetadataInt32(meta, kAndroidJpegQualityTag, 92);
    extractI420FromNV21(yuv, static_cast<int>(width), static_cast<int>(height),
                        static_cast<int>(stride), &frame);
    std::vector<uint8_t> encoded;
    jpeg::encodeI420ToJpeg(frame, &encoded, nullptr, nullptr);
    return mallocFromVector(encoded, outBuf, outSize) ? 0 : -1;
}

__attribute__((visibility("default")))
int tctApmJpegEncodeWithCrop(const uint8_t* yuv, uint32_t width, uint32_t height, uint32_t stride,
                             uint32_t /*cropX*/, uint32_t /*cropY*/, uint32_t /*cropW*/, uint32_t /*cropH*/,
                             const void* meta, uint8_t** outBuf, uint32_t* outSize) {
    return tctApmJpegEncode(yuv, width, height, stride, meta, outBuf, outSize);
}

__attribute__((visibility("default")))
int tctApmJpegEncodeHwBuf(AHardwareBuffer* hwBuf, const void* meta, uint8_t** outBuf, uint32_t* outSize) {
    I420Frame frame;
    frame.rotation = queryMetadataInt32(meta, kAndroidJpegOrientationTag, 0);
    frame.quality = queryMetadataInt32(meta, kAndroidJpegQualityTag, 92);
    if (!extractI420FromHardwareBuffer(hwBuf, &frame)) {
        fillFallbackColorBars(1280, 960, &frame);
    }
    std::vector<uint8_t> encoded;
    jpeg::encodeI420ToJpeg(frame, &encoded, nullptr, nullptr);
    return mallocFromVector(encoded, outBuf, outSize) ? 0 : -1;
}

__attribute__((visibility("default")))
int tctApmProcessOneNV21(const uint8_t* yuv, uint32_t width, uint32_t height, uint32_t stride,
                         int /*iso*/, int /*rot*/, const int* /*algoFlags*/, const void* meta,
                         void* outPtr) {
    if (!outPtr) return -1;
    std::lock_guard<std::mutex> lk(g_mu);
    I420Frame frame;
    frame.rotation = queryMetadataInt32(meta, kAndroidJpegOrientationTag, 0);
    frame.quality = queryMetadataInt32(meta, kAndroidJpegQualityTag, 92);
    extractI420FromNV21(yuv, static_cast<int>(width), static_cast<int>(height),
                        static_cast<int>(stride), &frame);
    std::vector<uint8_t>& dst = g_jpeg_ring[g_ring_idx++ & 3u];
    int encW = 0, encH = 0;
    jpeg::encodeI420ToJpeg(frame, &dst, &encW, &encH);
    auto* out = static_cast<TctProcessOut*>(outPtr);
    out->jpegData = dst.data();
    out->jpegSize = static_cast<uint32_t>(dst.size());
    out->width = static_cast<uint32_t>(encW);
    out->height = static_cast<uint32_t>(encH);
    out->stride = static_cast<uint32_t>(encW);
    out->graphicBufferSp = nullptr;
    return 0;
}

__attribute__((visibility("default")))
int tctApmOnPerFrameResult(const void* /*meta*/, void* /*previewResult*/) {
    return 0;
}

}  // extern "C"

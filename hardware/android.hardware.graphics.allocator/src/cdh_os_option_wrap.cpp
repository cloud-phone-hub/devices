// CDH Minigbm 链接期桥接（cdh_os_option_wrap.cpp）：
//
// 1. SwiftShader 软件光栅识别（drv_get_os_option，Android 14+）：
//    Android 16 上游 external/minigbm/cros_gralloc/cros_gralloc_driver.cc 在 lock() 中新增了门控：
//      if (!is_running_with_software_rendering_) {
//        if ((hnd->usage & (GRALLOC_USAGE_SW_READ_MASK | GRALLOC_USAGE_SW_WRITE_MASK)) == 0)
//          return -EINVAL;
//      }
//    上游 is_running_with_software_rendering() 仅检查 drv_get_os_option("ro.hardware.vulkan")
//    是否含 "pastel"。当云机启用 Vulkan interposer（ro.hardware.vulkan=mali）且基座为 SwiftShader
//    （ro.kernel.qemu.vulkan.base=pastel / gpu_id.cfg 的 ro.vendor.cdh.vulkan.base=pastel）时，
//    通过 -Wl,--wrap=drv_get_os_option 返回 "pastel"，避免队列呈现阶段 lock() 被 -EINVAL 拒绝。
//
// 2. HAL_PIXEL_FORMAT_YV12 平面步幅/偏移契约修正与宿主 VirGL 显式布局同步（drv_bo_create*，Android 13+）：
//    a) 上游 minigbm virtgpu_virgl.c:virgl_get_emulated_metadata() 将 DRM_FORMAT_YVU420_ANDROID
//       的 Cb/Cr 平面步幅与偏移均按全宽 metadata->width（ALIGN(width, 32)）计算：
//         strides = {W32, W32, W32}, offsets = {0, W32*H, W32*H + W32*(H/2)}
//       这违反了 Android <system/graphics.h> 对 HAL_PIXEL_FORMAT_YV12 的硬性约定：
//         yStride = ALIGN(width, 16), cStride = ALIGN(yStride / 2, 16)
//         V(Cr) 偏移 = yStride * height，U(Cb) 偏移 = yStride * height + cStride * (height / 2)
//    b) 同时，virtgpu_virgl 在非 host-gbm 宿主（如 macOS CGL）上走 DRM_IOCTL_VIRTGPU_RESOURCE_CREATE
//       创建宽 ALIGN(width, 32)、高 2*height 的 R8_UNORM 打包纹理（blob_mem=0），未修改的原厂/Lineage
//       Mesa libgallium_dri.so 导入此类非 blob 资源时不会主动发送 VIRGL_CCMD_PIPE_RESOURCE_SET_TYPE，
//       导致宿主 virglrenderer 无法获知真实可见宽度（如 1200 vs 1216）与半宽色度步幅（608 vs 1216），
//       出现全屏偏绿、y=H/2 水平断层与右侧 16px 对齐填充边。
//    c) 本桥接在分配完成后既修正 Guest bo->meta 的 Y/V/U 步幅与偏移，又立即通过 virtio-gpu
//       EXECBUFFER 向宿主发送 VIRGL_CCMD_PIPE_RESOURCE_SET_TYPE（按着色器采样序 Y, U, V 登记真实宽高与步幅），
//       对预编译 Mesa 库保持零修改。

#include <mutex>
#include <pthread.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <vector>
#include <xf86drm.h>

#include <cutils/properties.h>

extern "C" {
#include "drv_priv.h"
#include "external/virgl_hw.h"
#include "external/virtgpu_drm.h"
}

#include "cros_gralloc/cros_gralloc_buffer.h"

#define CDH_VIRGL_CCMD_PIPE_RESOURCE_SET_TYPE 49U
#define CDH_VIRGL_PIPE_RES_SET_TYPE_SIZE_3 14U
#define CDH_VIRGL_CMD0(cmd, obj, len) \
  ((uint32_t)(cmd) | ((uint32_t)(obj) << 8) | ((uint32_t)(len) << 16))

static void cdh_notify_virgl_yv12_layout(struct bo *bo, uint32_t y_stride,
                                         uint32_t c_stride, uint32_t u_offset,
                                         uint32_t v_offset) {
  if (bo == nullptr) {
    return;
  }
  const uint32_t bo_handle = drv_bo_get_plane_handle(bo, 0).u32;
  if (bo->is_test_buffer || bo_handle == 0 ||
      bo->drv == nullptr || bo->drv->fd < 0 || bo->drv->backend == nullptr ||
      bo->drv->backend->name == nullptr ||
      strcmp(bo->drv->backend->name, "virtgpu_virgl") != 0) {
    return;
  }

  struct drm_virtgpu_resource_info res_info = {};
  res_info.bo_handle = bo_handle;
  if (drmIoctl(bo->drv->fd, DRM_IOCTL_VIRTGPU_RESOURCE_INFO, &res_info) != 0 ||
      res_info.res_handle == 0) {
    return;
  }

  // 按 DRM_FORMAT_YVU420_ANDROID 物理与着色器采样槽位顺序（plane 0=Y, plane 1=V/Cr, plane 2=U/Cb）上报。
  uint32_t cmd[CDH_VIRGL_PIPE_RES_SET_TYPE_SIZE_3 + 1] = {
      CDH_VIRGL_CMD0(CDH_VIRGL_CCMD_PIPE_RESOURCE_SET_TYPE, 0,
                     CDH_VIRGL_PIPE_RES_SET_TYPE_SIZE_3),
      res_info.res_handle,
      VIRGL_FORMAT_R8_UNORM,
      0U,
      bo->meta.width,
      bo->meta.height,
      0U,
      0U,
      0U,
      y_stride,
      0U,
      c_stride,
      v_offset,
      c_stride,
      u_offset,
  };

  struct drm_virtgpu_execbuffer exec = {};
  exec.size = sizeof(cmd);
  exec.command = static_cast<uint64_t>(reinterpret_cast<uintptr_t>(cmd));
  exec.bo_handles =
      static_cast<uint64_t>(reinterpret_cast<uintptr_t>(&bo_handle));
  exec.num_bo_handles = 1;
  exec.fence_fd = -1;
  (void)drmIoctl(bo->drv->fd, DRM_IOCTL_VIRTGPU_EXECBUFFER, &exec);
}

static void cdh_fixup_yv12_bo_layout(struct bo *bo) {
  if (bo == nullptr || bo->meta.format != DRM_FORMAT_YVU420_ANDROID ||
      bo->meta.num_planes != 3) {
    return;
  }
  const uint32_t y_stride = bo->meta.strides[0];
  if (y_stride < 16U || bo->meta.strides[1] != y_stride) {
    return;
  }
  const uint32_t c_stride = ((y_stride / 2U) + 15U) & ~15U;
  const uint32_t y_rows = bo->meta.height;
  const uint32_t c_rows = (y_rows + 1U) / 2U;
  const uint64_t y_size = static_cast<uint64_t>(y_stride) * y_rows;
  const uint64_t c_size = static_cast<uint64_t>(c_stride) * c_rows;
  if (y_size == 0 || c_size == 0 ||
      y_size + 2ULL * c_size > bo->meta.total_size ||
      y_size + 2ULL * c_size > UINT32_MAX) {
    return;
  }

  const uint32_t v_offset = static_cast<uint32_t>(y_size);
  const uint32_t u_offset = static_cast<uint32_t>(y_size + c_size);

  bo->meta.strides[0] = y_stride;
  bo->meta.offsets[0] = 0;
  bo->meta.sizes[0] = static_cast<uint32_t>(y_size);

  bo->meta.strides[1] = c_stride;
  bo->meta.offsets[1] = v_offset;
  bo->meta.sizes[1] = static_cast<uint32_t>(c_size);

  bo->meta.strides[2] = c_stride;
  bo->meta.offsets[2] = u_offset;
  bo->meta.sizes[2] = static_cast<uint32_t>(c_size);

  cdh_notify_virgl_yv12_layout(bo, y_stride, c_stride, u_offset, v_offset);
}

// 3. FLEX_YCbCr_420_888 纹理采样平面提升（drv_resolve_format_and_use_flags，Android 13+）：
//    上游 virtgpu_virgl 在 3D 模式下将 DRM_FORMAT_FLEX_YCbCr_420_888 固定解析为 2-plane
//    DRM_FORMAT_NV12，但在无 host-gbm 的宿主（如 macOS CGL）上，宿主 virglrenderer 仅对
//    3-plane DRM_FORMAT_YVU420_ANDROID（LINEAR 且不含 CAMERA_WRITE/SCANOUT）建立
//    aux_plane_gl_id[0..2] 色度辅助纹理，导致 ImageReader(YUV_420_888 + GPU_SAMPLED_IMAGE)
//    经 OES 外部纹理渲染时 UV 采样全 0（画面呈绿/青色）。
//    Flexible YUV420 消费端/生产端均通过 lockYCbCr/planes 动态读取 3 平面指针与步幅，
//    故对非编解码用途的纹理采样请求解析为 DRM_FORMAT_YVU420_ANDROID + BO_USE_LINEAR，
//    随后由 cdh_fixup_yv12_bo_layout 同步 Guest/Host 步幅契约，实现零侵入真彩色渲染。
extern "C" void __real_drv_resolve_format_and_use_flags(
    struct driver *drv, uint32_t format, uint64_t use_flags,
    uint32_t *out_format, uint64_t *out_use_flags);

extern "C" void __wrap_drv_resolve_format_and_use_flags(
    struct driver *drv, uint32_t format, uint64_t use_flags,
    uint32_t *out_format, uint64_t *out_use_flags) {
  __real_drv_resolve_format_and_use_flags(drv, format, use_flags, out_format,
                                          out_use_flags);
  if (drv == nullptr || drv->backend == nullptr ||
      drv->backend->name == nullptr ||
      strcmp(drv->backend->name, "virtgpu_virgl") != 0 ||
      out_format == nullptr || out_use_flags == nullptr) {
    return;
  }
  if (format == DRM_FORMAT_FLEX_YCbCr_420_888 &&
      *out_format == DRM_FORMAT_NV12 &&
      (use_flags & BO_USE_TEXTURE) != 0 &&
      (use_flags & (BO_USE_HW_VIDEO_DECODER | BO_USE_HW_VIDEO_ENCODER)) == 0) {
    // 宿主 virglrenderer 的 is_mem_yv12() / vrend_renderer_transfer_internal() 要求
    // bind 同时具备 VIRGL_BIND_LINEAR 与 VIRGL_BIND_MINIGBM_SW_{READ,WRITE}_* 才会建立并更新
    // aux_plane_gl_id[0..2]（如三星相机照片预览 SurfaceView 原始 usage=0x20900 仅含
    // CAMERA_OUTPUT|HW_COMPOSER|GPU_TEXTURE，剥离 CAMERA_WRITE 后若不补齐 SW_READ/WRITE，
    // 宿主将跳过 alloc_yuv_tex() 导致整张 2*H R8 模拟纹理被原样采样）。
    const uint64_t cand_flags =
        (*out_use_flags &
         ~(BO_USE_SCANOUT | BO_USE_CAMERA_WRITE | BO_USE_CAMERA_READ)) |
        BO_USE_LINEAR | BO_USE_SW_READ_OFTEN | BO_USE_SW_WRITE_OFTEN;
    if (drv_get_combination(drv, DRM_FORMAT_YVU420_ANDROID, cand_flags) !=
        nullptr) {
      *out_format = DRM_FORMAT_YVU420_ANDROID;
      *out_use_flags = cand_flags;
    }
  }
}

extern "C" struct bo *__real_drv_bo_create(struct driver *drv, uint32_t width,
                                           uint32_t height, uint32_t format,
                                           uint64_t use_flags);

extern "C" struct bo *__wrap_drv_bo_create(struct driver *drv, uint32_t width,
                                           uint32_t height, uint32_t format,
                                           uint64_t use_flags) {
  struct bo *bo = __real_drv_bo_create(drv, width, height, format, use_flags);
  cdh_fixup_yv12_bo_layout(bo);
  return bo;
}

extern "C" struct bo *__real_drv_bo_create_with_modifiers(
    struct driver *drv, uint32_t width, uint32_t height, uint32_t format,
    const uint64_t *modifiers, uint32_t count);

extern "C" struct bo *__wrap_drv_bo_create_with_modifiers(
    struct driver *drv, uint32_t width, uint32_t height, uint32_t format,
    const uint64_t *modifiers, uint32_t count) {
  struct bo *bo = __real_drv_bo_create_with_modifiers(
      drv, width, height, format, modifiers, count);
  cdh_fixup_yv12_bo_layout(bo);
  return bo;
}

// 4. HAL_PIXEL_FORMAT_YCrCb_420_SP (17 = 0x11, NV21) 写锁解交错桥接（Android 13+）：
//    VirGL minigbm 在非 host-gbm 宿主上仅对 3-plane DRM_FORMAT_YVU420_ANDROID 建立色度采样纹理，
//    故 CdhAllocator 对带纹理采样标志的 NV21 请求（如三星相机照片预览 SurfaceView）借道
//    DRM_FORMAT_YVU420_ANDROID 分配并回写 droid_format=17。调用方按 Android <system/graphics.h>
//    NV21 契约调用单平面 GraphicBuffer::lock(WRITE)，将交错 [V0, U0, V1, U1, ...]（行步幅 y_stride）
//    写入 base + v_off。此处在最后一次 unlock() 触发 DRM_IOCTL_VIRTGPU_TRANSFER_TO_HOST 之前，
//    将交错 NV21 色度解交错写入 Plane 1 (V/Cr, v_off, c_stride) 与 Plane 2 (U/Cb, u_off, c_stride)，
//    使宿主 VirGL 无需进程名硬编码即可呈现真彩色画面。
namespace {

constexpr int32_t kHalPixelFormatYCrCb420Sp = 17;  // HAL_PIXEL_FORMAT_YCrCb_420_SP (NV21)

struct CdhNv21WriteLockEntry {
  cros_gralloc_buffer *buf = nullptr;
  uint8_t *base = nullptr;
  int depth = 0;
  bool writable = false;
};

std::mutex g_nv21_lock_mu;
std::vector<CdhNv21WriteLockEntry> g_nv21_locks;

void cdh_deinterleave_nv21_to_yvu420(cros_gralloc_buffer *self, uint8_t *base) {
  if (self == nullptr || base == nullptr) {
    return;
  }
  const uint32_t w = self->get_width();
  const uint32_t h = self->get_height();
  const uint32_t y_stride = self->get_plane_stride(0);
  const uint32_t c_stride = self->get_plane_stride(1);
  const uint32_t v_off = self->get_plane_offset(1);
  const uint32_t u_off = self->get_plane_offset(2);
  const uint64_t total_size = self->get_total_size();
  const uint32_t c_cols = (w + 1U) / 2U;
  const uint32_t c_rows = (h + 1U) / 2U;
  if (c_cols == 0 || c_rows == 0 || 2U * c_cols > y_stride || c_cols > c_stride) {
    return;
  }
  const uint64_t src_end = static_cast<uint64_t>(v_off) +
                           static_cast<uint64_t>(c_rows - 1U) * y_stride +
                           2ULL * c_cols;
  const uint64_t plane_bytes = static_cast<uint64_t>(c_rows) * c_stride;
  const uint64_t v_end = static_cast<uint64_t>(v_off) + plane_bytes;
  const uint64_t u_end = static_cast<uint64_t>(u_off) + plane_bytes;
  if (src_end > total_size || v_end > total_size || u_end > total_size) {
    return;
  }

  thread_local std::vector<uint8_t> v_plane;
  thread_local std::vector<uint8_t> u_plane;
  v_plane.assign(static_cast<size_t>(plane_bytes), 128U);
  u_plane.assign(static_cast<size_t>(plane_bytes), 128U);

  for (uint32_t r = 0; r < c_rows; ++r) {
    const uint8_t *src_row = base + v_off + static_cast<size_t>(r) * y_stride;
    uint8_t *dst_v = v_plane.data() + static_cast<size_t>(r) * c_stride;
    uint8_t *dst_u = u_plane.data() + static_cast<size_t>(r) * c_stride;
    for (uint32_t c = 0; c < c_cols; ++c) {
      dst_v[c] = src_row[2U * c];       // Cr (V) -> Plane 1
      dst_u[c] = src_row[2U * c + 1U];  // Cb (U) -> Plane 2
    }
  }

  memcpy(base + v_off, v_plane.data(), static_cast<size_t>(plane_bytes));
  memcpy(base + u_off, u_plane.data(), static_cast<size_t>(plane_bytes));
}

}  // namespace

extern "C" int32_t __real__ZN19cros_gralloc_buffer4lockEPK9rectanglejPPh(
    cros_gralloc_buffer *self, const struct rectangle *rect, uint32_t map_flags,
    uint8_t **addr);

extern "C" int32_t __wrap__ZN19cros_gralloc_buffer4lockEPK9rectanglejPPh(
    cros_gralloc_buffer *self, const struct rectangle *rect, uint32_t map_flags,
    uint8_t **addr) {
  int32_t ret = __real__ZN19cros_gralloc_buffer4lockEPK9rectanglejPPh(
      self, rect, map_flags, addr);
  if (ret == 0 && self != nullptr &&
      self->get_android_format() == kHalPixelFormatYCrCb420Sp &&
      self->get_format() == DRM_FORMAT_YVU420_ANDROID &&
      self->get_num_planes() == 3) {
    const bool is_write =
        (map_flags & BO_MAP_WRITE) != 0 && addr != nullptr && addr[0] != nullptr;
    std::lock_guard<std::mutex> lk(g_nv21_lock_mu);
    for (auto &entry : g_nv21_locks) {
      if (entry.buf == self) {
        ++entry.depth;
        if (is_write) {
          entry.writable = true;
          entry.base = addr[0];
        }
        return ret;
      }
    }
    if (is_write) {
      if (g_nv21_locks.size() >= 64) {
        g_nv21_locks.erase(g_nv21_locks.begin());
      }
      g_nv21_locks.push_back(CdhNv21WriteLockEntry{self, addr[0], 1, true});
    }
  }
  return ret;
}

extern "C" int32_t __real__ZN19cros_gralloc_buffer6unlockEv(
    cros_gralloc_buffer *self);

extern "C" int32_t __wrap__ZN19cros_gralloc_buffer6unlockEv(
    cros_gralloc_buffer *self) {
  uint8_t *write_base = nullptr;
  if (self != nullptr &&
      self->get_android_format() == kHalPixelFormatYCrCb420Sp &&
      self->get_format() == DRM_FORMAT_YVU420_ANDROID) {
    std::lock_guard<std::mutex> lk(g_nv21_lock_mu);
    for (auto it = g_nv21_locks.begin(); it != g_nv21_locks.end(); ++it) {
      if (it->buf == self) {
        if (--(it->depth) <= 0) {
          if (it->writable) {
            write_base = it->base;
          }
          g_nv21_locks.erase(it);
        }
        break;
      }
    }
  }
  if (write_base != nullptr) {
    cdh_deinterleave_nv21_to_yvu420(self, write_base);
  }
  return __real__ZN19cros_gralloc_buffer6unlockEv(self);
}

// 5. CPU 映射读写权限兼容（drv_get_prot，Android 13+）：
//    上游 minigbm drv_get_prot() 仅在 BO_MAP_WRITE 置位时附带 PROT_WRITE，对仅声明
//    GRALLOC_USAGE_SW_READ_OFTEN 的 ImageReader 缓冲（如 Pixel GoogleCamera HDR+
//    pck-temporal-bi 消费的 RAW10 帧）以只读 r-- 映射。真机厂商 Gralloc 的 dma-buf mmap
//    普遍提供 PROT_READ | PROT_WRITE，GoogleCamera 等应用会对 RAW10 缓冲做原地写入，
//    在 r-- 映射下触发 SIGSEGV (SEGV_ACCERR)。此处通过 --wrap=drv_get_prot 在 map_flags
//    非 0 时返回 PROT_READ | PROT_WRITE，且不改变 map_flags，避免 unlock() 多余 GPU 写回。
extern "C" int __real_drv_get_prot(uint32_t map_flags);

extern "C" int __wrap_drv_get_prot(uint32_t map_flags) {
  if (map_flags != 0) {
    return PROT_READ | PROT_WRITE;
  }
  return __real_drv_get_prot(map_flags);
}

// Android 13 的 external/minigbm 尚未引入 drv_get_os_option 与 !is_running_with_software_rendering_ 门控；
// 仅在 Android 14+ 编译该链接期 --wrap 符号，避免 Android 13 mapper.minigbm.so 残留未定义 __real_drv_get_os_option。
#if !defined(CDH_ANDROID_VERSION) || CDH_ANDROID_VERSION >= 14

#if defined(__LP64__)
#define CDH_GPU_ID_CFG_PATH "/vendor/lib64/egl/gpu_id.cfg"
#else
#define CDH_GPU_ID_CFG_PATH "/vendor/lib/egl/gpu_id.cfg"
#endif

extern "C" const char *__real_drv_get_os_option(const char *name);

static bool cdh_cfg_has_pastel_base() {
  FILE *fp = fopen(CDH_GPU_ID_CFG_PATH, "re");
  if (fp == nullptr) {
    return false;
  }
  char line[256];
  bool found = false;
  while (fgets(line, sizeof(line), fp) != nullptr) {
    char *p = line;
    while (*p == ' ' || *p == '\t') {
      ++p;
    }
    if (strncmp(p, "ro.vendor.cdh.vulkan.base=", 26) == 0) {
      if (strstr(p + 26, "pastel") != nullptr) {
        found = true;
      }
      break;
    }
  }
  fclose(fp);
  return found;
}

extern "C" const char *__wrap_drv_get_os_option(const char *name) {
  const char *val = __real_drv_get_os_option(name);
  if (name != nullptr && strcmp(name, "ro.hardware.vulkan") == 0) {
    if (val != nullptr && strstr(val, "pastel") != nullptr) {
      return val;
    }
    char base[PROPERTY_VALUE_MAX] = {0};
    if (property_get("ro.kernel.qemu.vulkan.base", base, "") > 0 &&
        strstr(base, "pastel") != nullptr) {
      return "pastel";
    }
    if (property_get("ro.vendor.cdh.vulkan.base", base, "") > 0 &&
        strstr(base, "pastel") != nullptr) {
      return "pastel";
    }
    if (cdh_cfg_has_pastel_base()) {
      return "pastel";
    }
  }
  return val;
}

#endif  // !defined(CDH_ANDROID_VERSION) || CDH_ANDROID_VERSION >= 14

#include "ben_common.hpp"

int64_t GpuInfo__vram_pct(const GpuInfo& self) {
  BEN_TRACE_FN("GpuInfo__vram_pct", "src/core_gpu.ben", 33);
  BEN_TRACE_LINE(34);
  if ((self.vram_total_bytes <= static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(36);
  return ((self.vram_used_bytes * static_cast<int64_t>(100LL)) / self.vram_total_bytes);
}

int64_t GpuInfo__gtt_pct(const GpuInfo& self) {
  BEN_TRACE_FN("GpuInfo__gtt_pct", "src/core_gpu.ben", 38);
  BEN_TRACE_LINE(39);
  if ((self.gtt_total_bytes <= static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(41);
  return ((self.gtt_used_bytes * static_cast<int64_t>(100LL)) / self.gtt_total_bytes);
}


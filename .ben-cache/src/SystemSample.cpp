#include "ben_common.hpp"

int64_t SystemSample__mem_pct(const SystemSample& self) {
  BEN_TRACE_FN("SystemSample__mem_pct", "src/core_system.ben", 75);
  BEN_TRACE_LINE(76);
  if ((self.mem_total_kib <= static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(78);
  return ((self.mem_used_kib * static_cast<int64_t>(100LL)) / self.mem_total_kib);
}

int64_t SystemSample__swap_used_kib(const SystemSample& self) {
  BEN_TRACE_FN("SystemSample__swap_used_kib", "src/core_system.ben", 80);
  BEN_TRACE_LINE(81);
  auto used = (self.swap_total_kib - self.swap_free_kib);
  BEN_TRACE_LINE(82);
  if ((used < static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(84);
  return used;
}


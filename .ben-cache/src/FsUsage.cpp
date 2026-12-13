#include "ben_common.hpp"

int64_t FsUsage__pct(const FsUsage& self) {
  BEN_TRACE_FN("FsUsage__pct", "src/core_system.ben", 43);
  BEN_TRACE_LINE(44);
  if ((self.total_bytes <= static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(46);
  return ((self.used_bytes * static_cast<int64_t>(100LL)) / self.total_bytes);
}


#include "ben_common.hpp"

SystemSample SystemTracker__sample_sys(SystemTracker& self) {
  BEN_TRACE_FN("SystemTracker__sample_sys", "src/core_system.ben", 415);
  BEN_TRACE_LINE(416);
  return core_system__sample_system(self);
}


#include "ben_common.hpp"

int64_t CpuTimes__total(const CpuTimes& self) {
  BEN_TRACE_FN("CpuTimes__total", "src/core_system.ben", 19);
  BEN_TRACE_LINE(20);
  return (((((((self.user + self.nice) + self.sys) + self.idle) + self.iowait) + self.irq) + self.softirq) + self.steal);
}


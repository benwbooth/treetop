#include "ben_common.hpp"

NetSample NetTracker__sample_net_state(NetTracker& self) {
  BEN_TRACE_FN("NetTracker__sample_net_state", "src/core_net.ben", 122);
  BEN_TRACE_LINE(123);
  return core_net__sample_net(self);
}


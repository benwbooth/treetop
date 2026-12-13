#include "ben_common.hpp"

Engine core_engine__new_engine() {
  BEN_TRACE_FN("core_engine__new_engine", "src/core_engine.ben", 34);
  BEN_TRACE_LINE(35);
  return Engine{core_system__new_tracker(), core_net__new_tracker(), core_processes__new_tracker(), {}, {}, {}, {}, {}, {}, {}, {}, {}};
}

void core_engine__push_hist(ben::Array<int64_t>& arr, int64_t v, int64_t max_len) {
  BEN_TRACE_FN("core_engine__push_hist", "src/core_engine.ben", 40);
  BEN_TRACE_LINE(41);
  arr.push_back(v);
  BEN_TRACE_LINE(42);
  if ((__ben_field_or_len(arr) > max_len)) {
    ben::Array<int64_t> trimmed;
    int64_t i = (__ben_field_or_len(arr) - max_len);
    while ((i < __ben_field_or_len(arr))) {
      trimmed.push_back(arr[i]);
      i += static_cast<int64_t>(1LL);
    }
    arr = ben::move(trimmed);
  }
}

ben::String core_engine__hist_csv(const ben::Array<int64_t>& arr) {
  BEN_TRACE_FN("core_engine__hist_csv", "src/core_engine.ben", 50);
  BEN_TRACE_LINE(51);
  ben::Array<ben::String> parts;
  BEN_TRACE_LINE(52);
  { auto __ben_iter = arr;
  for (const auto& v : __ben_iter) {
    parts.push_back(ben::to_str(v));
  } }
  BEN_TRACE_LINE(54);
  return ben::str_join(parts, ben::String(","));
}


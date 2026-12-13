#include "ben_common.hpp"

ben::String core_format__bytes_human(int64_t b) {
  BEN_TRACE_FN("core_format__bytes_human", "src/core_format.ben", 5);
  BEN_TRACE_LINE(6);
  if ((b < static_cast<int64_t>(1024LL))) {
    return (ben::to_str(b) + ben::String(" B"));
  }
  BEN_TRACE_LINE(8);
  if ((b < static_cast<int64_t>(1048576LL))) {
    auto k = ((b * static_cast<int64_t>(10LL)) / static_cast<int64_t>(1024LL));
    return (ben::to_str((k / static_cast<int64_t>(10LL))) + ben::String(".") + ben::to_str((k % static_cast<int64_t>(10LL))) + ben::String(" KiB"));
  }
  BEN_TRACE_LINE(11);
  if ((b < static_cast<int64_t>(1073741824LL))) {
    auto m = ((b * static_cast<int64_t>(10LL)) / static_cast<int64_t>(1048576LL));
    return (ben::to_str((m / static_cast<int64_t>(10LL))) + ben::String(".") + ben::to_str((m % static_cast<int64_t>(10LL))) + ben::String(" MiB"));
  }
  BEN_TRACE_LINE(14);
  auto g = ((b * static_cast<int64_t>(10LL)) / static_cast<int64_t>(1073741824LL));
  BEN_TRACE_LINE(15);
  return (ben::to_str((g / static_cast<int64_t>(10LL))) + ben::String(".") + ben::to_str((g % static_cast<int64_t>(10LL))) + ben::String(" GiB"));
}

ben::String core_format__kib_human(int64_t kib) {
  BEN_TRACE_FN("core_format__kib_human", "src/core_format.ben", 17);
  BEN_TRACE_LINE(18);
  return core_format__bytes_human((kib * static_cast<int64_t>(1024LL)));
}

ben::String core_format__rate_human(int64_t bps) {
  BEN_TRACE_FN("core_format__rate_human", "src/core_format.ben", 20);
  BEN_TRACE_LINE(21);
  if ((bps <= static_cast<int64_t>(0LL))) {
    return ben::String("0 B/s");
  }
  BEN_TRACE_LINE(23);
  if ((bps < static_cast<int64_t>(1024LL))) {
    return (ben::to_str(bps) + ben::String(" B/s"));
  }
  BEN_TRACE_LINE(25);
  if ((bps < static_cast<int64_t>(1048576LL))) {
    auto k = ((bps * static_cast<int64_t>(10LL)) / static_cast<int64_t>(1024LL));
    return (ben::to_str((k / static_cast<int64_t>(10LL))) + ben::String(".") + ben::to_str((k % static_cast<int64_t>(10LL))) + ben::String(" KiB/s"));
  }
  BEN_TRACE_LINE(28);
  if ((bps < static_cast<int64_t>(1073741824LL))) {
    auto m = ((bps * static_cast<int64_t>(10LL)) / static_cast<int64_t>(1048576LL));
    return (ben::to_str((m / static_cast<int64_t>(10LL))) + ben::String(".") + ben::to_str((m % static_cast<int64_t>(10LL))) + ben::String(" MiB/s"));
  }
  BEN_TRACE_LINE(31);
  auto g = ((bps * static_cast<int64_t>(10LL)) / static_cast<int64_t>(1073741824LL));
  BEN_TRACE_LINE(32);
  return (ben::to_str((g / static_cast<int64_t>(10LL))) + ben::String(".") + ben::to_str((g % static_cast<int64_t>(10LL))) + ben::String(" GiB/s"));
}

ben::String core_format__pct_x10(int64_t x10) {
  BEN_TRACE_FN("core_format__pct_x10", "src/core_format.ben", 34);
  BEN_TRACE_LINE(35);
  auto v = x10;
  BEN_TRACE_LINE(36);
  if ((v < static_cast<int64_t>(0LL))) {
    v = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(38);
  return (ben::to_str((v / static_cast<int64_t>(10LL))) + ben::String(".") + ben::to_str((v % static_cast<int64_t>(10LL))));
}

ben::String core_format__uptime_human(int64_t secs) {
  BEN_TRACE_FN("core_format__uptime_human", "src/core_format.ben", 40);
  BEN_TRACE_LINE(41);
  auto days = (secs / static_cast<int64_t>(86400LL));
  BEN_TRACE_LINE(42);
  auto hours = ((secs % static_cast<int64_t>(86400LL)) / static_cast<int64_t>(3600LL));
  BEN_TRACE_LINE(43);
  auto mins = ((secs % static_cast<int64_t>(3600LL)) / static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(44);
  if ((days > static_cast<int64_t>(0LL))) {
    return (ben::to_str(days) + ben::String("d ") + ben::to_str(hours) + ben::String("h ") + ben::to_str(mins) + ben::String("m"));
  }
  BEN_TRACE_LINE(46);
  if ((hours > static_cast<int64_t>(0LL))) {
    return (ben::to_str(hours) + ben::String("h ") + ben::to_str(mins) + ben::String("m"));
  }
  BEN_TRACE_LINE(48);
  return (ben::to_str(mins) + ben::String("m"));
}

ben::String core_format__pad_left(const ben::String& s, int64_t width) {
  BEN_TRACE_FN("core_format__pad_left", "src/core_format.ben", 50);
  BEN_TRACE_LINE(51);
  if ((__ben_field_or_len(s) >= width)) {
    return s;
  }
  BEN_TRACE_LINE(53);
  auto pad = string__repeat(ben::String(" "), (width - __ben_field_or_len(s)));
  BEN_TRACE_LINE(54);
  return (ben::to_str(pad) + ben::to_str(s));
}

ben::String core_format__pad_right(const ben::String& s, int64_t width) {
  BEN_TRACE_FN("core_format__pad_right", "src/core_format.ben", 56);
  BEN_TRACE_LINE(57);
  if ((__ben_field_or_len(s) >= width)) {
    return ben::ben_slice(s, static_cast<int64_t>(0LL), width);
  }
  BEN_TRACE_LINE(59);
  auto pad = string__repeat(ben::String(" "), (width - __ben_field_or_len(s)));
  BEN_TRACE_LINE(60);
  return (ben::to_str(s) + ben::to_str(pad));
}

ben::String core_format__trunc(const ben::String& s, int64_t width) {
  BEN_TRACE_FN("core_format__trunc", "src/core_format.ben", 62);
  BEN_TRACE_LINE(63);
  if ((width <= static_cast<int64_t>(0LL))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(65);
  if ((__ben_field_or_len(s) <= width)) {
    return s;
  }
  BEN_TRACE_LINE(67);
  if ((width <= static_cast<int64_t>(2LL))) {
    return ben::ben_slice(s, static_cast<int64_t>(0LL), width);
  }
  BEN_TRACE_LINE(69);
  return (ben::to_str(ben::ben_slice(s, static_cast<int64_t>(0LL), (width - static_cast<int64_t>(1LL)))) + ben::String("…"));
}


#include "ben_common.hpp"

ben::String core_command__compact_store_path(const ben::String& arg, const ben::String& style) {
  BEN_TRACE_FN("core_command__compact_store_path", "src/core_command.ben", 6);
  BEN_TRACE_LINE(7);
  if ((style == ben::String("full"))) {
    return arg;
  }
  BEN_TRACE_LINE(9);
  auto pfx = ben::String("");
  BEN_TRACE_LINE(10);
  if (ben::str_starts_with(arg, ben::String("/nix/store/"))) {
    pfx = ben::String("/nix/store/");
  } else {
    if (ben::str_starts_with(arg, ben::String("/ben/store/"))) {
      pfx = ben::String("/ben/store/");
    } else {
      return arg;
    }
  }
  BEN_TRACE_LINE(16);
  auto rest = ben::ben_slice(arg, __ben_field_or_len(pfx), static_cast<int64_t>(arg.size()));
  BEN_TRACE_LINE(17);
  if (((__ben_field_or_len(rest) > static_cast<int64_t>(33LL)) && (ben::ben_slice(rest, static_cast<int64_t>(32LL), static_cast<int64_t>(33LL)) == ben::String("-")))) {
    if ((style == ben::String("hash"))) {
      return (ben::to_str(pfx) + ben::to_str(ben::ben_slice(rest, static_cast<int64_t>(0LL), static_cast<int64_t>(8LL))) + ben::String("…") + ben::to_str(ben::ben_slice(rest, static_cast<int64_t>(32LL), static_cast<int64_t>(rest.size()))));
    }
    return (ben::String("…") + ben::to_str(ben::ben_slice(rest, static_cast<int64_t>(32LL), static_cast<int64_t>(rest.size()))));
  }
  BEN_TRACE_LINE(21);
  return arg;
}

ben::String core_command__format_cmdline(const ben::String& raw, const ben::String& style) {
  BEN_TRACE_FN("core_command__format_cmdline", "src/core_command.ben", 23);
  BEN_TRACE_LINE(24);
  auto parts = ben::str_split(raw.trim(), ben::String(" "));
  BEN_TRACE_LINE(25);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(26);
  { auto __ben_iter = parts;
  for (const auto& p : __ben_iter) {
    if ((!p.empty())) {
      out.push_back(core_command__compact_store_path(p, style));
    }
  } }
  BEN_TRACE_LINE(29);
  return ben::str_join(out, ben::String(" "));
}


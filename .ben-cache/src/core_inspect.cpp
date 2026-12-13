#include "ben_common.hpp"

ben::String core_inspect__classify_fd(const ben::String& target) {
  BEN_TRACE_FN("core_inspect__classify_fd", "src/core_inspect.ben", 28);
  BEN_TRACE_LINE(29);
  if (ben::str_starts_with(target, ben::String("socket:["))) {
    return ben::String("socket");
  }
  BEN_TRACE_LINE(31);
  if (ben::str_starts_with(target, ben::String("pipe:["))) {
    return ben::String("pipe");
  }
  BEN_TRACE_LINE(33);
  if (ben::str_starts_with(target, ben::String("anon_inode:"))) {
    return ben::String("anon");
  }
  BEN_TRACE_LINE(35);
  if (ben::str_starts_with(target, ben::String("/dev/"))) {
    return ben::String("device");
  }
  BEN_TRACE_LINE(37);
  if (ben::str_starts_with(target, ben::String("/memfd:"))) {
    return ben::String("memfd");
  }
  BEN_TRACE_LINE(39);
  return ben::String("file");
}

ben::Array<ben::String> core_inspect__list_dir_entries(const ben::String& dir) {
  BEN_TRACE_FN("core_inspect__list_dir_entries", "src/core_inspect.ben", 41);
  BEN_TRACE_LINE(42);
  auto r = fs_list_dir(dir);
  BEN_TRACE_LINE(43);
  if (static_cast<bool>(r)) {
    return r.unwrap();
  }
  BEN_TRACE_LINE(45);
  return {};
}

ProcDetail core_inspect__inspect_pid(int64_t pid) {
  BEN_TRACE_FN("core_inspect__inspect_pid", "src/core_inspect.ben", 47);
  BEN_TRACE_LINE(48);
  auto d = ProcDetail{pid, {}, {}, static_cast<int64_t>(1LL), {}, {}, {}, {}, {}, {}, {}, {}, {}, {}};
  BEN_TRACE_LINE(49);
  auto pdir = (ben::String("/proc/") + ben::to_str(pid));
  BEN_TRACE_LINE(50);
  auto st = ben::or_else(fs__read_text((ben::to_str(pdir) + ben::String("/status"))), ben::String(""));
  BEN_TRACE_LINE(51);
  { auto __ben_iter = ben::RsValue::field_or_lines(st);
  for (const auto& line : __ben_iter) {
    if (ben::str_starts_with(line, ben::String("Name:"))) {
      d.name = ben::ben_slice(line, static_cast<int64_t>(5LL), static_cast<int64_t>(line.size())).trim();
    } else {
      if (ben::str_starts_with(line, ben::String("State:"))) {
        d.state = ben::ben_slice(line, static_cast<int64_t>(6LL), static_cast<int64_t>(line.size())).trim();
      } else {
        if (ben::str_starts_with(line, ben::String("Threads:"))) {
          d.threads = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(line, static_cast<int64_t>(8LL), static_cast<int64_t>(line.size())).trim())), static_cast<int64_t>(1LL));
        } else {
          if (ben::str_starts_with(line, ben::String("VmRSS:"))) {
            { auto __ben_iter = ben::str_split(ben::ben_slice(line, static_cast<int64_t>(6LL), static_cast<int64_t>(line.size())).trim(), ben::String(" "));
            for (const auto& tok : __ben_iter) {
              if ((!tok.empty())) {
                d.rss_kib = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(tok)), static_cast<int64_t>(0LL));
                break;
              }
            } }
          }
        }
      }
    }
  } }
  BEN_TRACE_LINE(63);
  d.exe = fs__read_link((ben::String("/proc/") + ben::to_str(pid) + ben::String("/exe")));
  BEN_TRACE_LINE(64);
  d.cmdline = ben::or_else(fs__read_text((ben::to_str(pdir) + ben::String("/cmdline"))), ben::String("")).trim();
  BEN_TRACE_LINE(65);
  auto cg = ben::or_else(fs__read_text((ben::to_str(pdir) + ben::String("/cgroup"))), ben::String(""));
  BEN_TRACE_LINE(66);
  { auto __ben_iter = ben::RsValue::field_or_lines(cg);
  for (const auto& line : __ben_iter) {
    if ((ben::contains_any(line, ben::String(".service")) || ben::contains_any(line, ben::String(".scope")))) {
      auto parts = ben::str_split(line, ben::String("/"));
      d.unit = parts[(-static_cast<int64_t>(1LL))];
      break;
    }
  } }
  BEN_TRACE_LINE(71);
  auto io_raw = ben::or_else(fs__read_text((ben::to_str(pdir) + ben::String("/io"))), ben::String(""));
  BEN_TRACE_LINE(72);
  { auto __ben_iter = ben::RsValue::field_or_lines(io_raw);
  for (const auto& line : __ben_iter) {
    if (ben::str_starts_with(line, ben::String("read_bytes:"))) {
      d.io_read_bytes = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(line, static_cast<int64_t>(11LL), static_cast<int64_t>(line.size())).trim())), static_cast<int64_t>(0LL));
    } else {
      if (ben::str_starts_with(line, ben::String("write_bytes:"))) {
        d.io_write_bytes = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(line, static_cast<int64_t>(12LL), static_cast<int64_t>(line.size())).trim())), static_cast<int64_t>(0LL));
      }
    }
  } }
  BEN_TRACE_LINE(79);
  auto fd_list = core_inspect__list_dir_entries((ben::to_str(pdir) + ben::String("/fd")));
  BEN_TRACE_LINE(80);
  d.fd_count = __ben_field_or_len(fd_list);
  BEN_TRACE_LINE(81);
  int64_t fi = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(82);
  while (((fi < __ben_field_or_len(fd_list)) && (fi < static_cast<int64_t>(40LL)))) {
    auto fn_ = fd_list[fi];
    auto tgt = fs__read_link((ben::String("/proc/") + ben::to_str(pid) + ben::String("/fd/") + ben::to_str(fn_)));
    if ((!tgt.empty())) {
      d.fds.push_back(FdEntry{fn_, core_inspect__classify_fd(tgt), tgt});
    }
    fi += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(93);
  auto env_raw = ben::or_else(fs__read_text((ben::to_str(pdir) + ben::String("/environ"))), ben::String(""));
  BEN_TRACE_LINE(94);
  if ((!env_raw.empty())) {
    { auto __ben_iter = ben::str_split(env_raw, ben::String("\n"));
    for (const auto& e : __ben_iter) {
      auto t = e.trim();
      if ((!t.empty())) {
        d.env_count += static_cast<int64_t>(1LL);
        if ((__ben_field_or_len(d.env_vars) < static_cast<int64_t>(30LL))) {
          d.env_vars.push_back(t);
        }
      }
    } }
  }
  BEN_TRACE_LINE(102);
  return d;
}


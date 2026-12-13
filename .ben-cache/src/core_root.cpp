#include "ben_common.hpp"

void core_root__inspect_main(int64_t pid) {
  BEN_TRACE_FN("core_root__inspect_main", "src/core_root.ben", 12);
  BEN_TRACE_LINE(13);
  auto d = core_inspect__inspect_pid(pid);
  BEN_TRACE_LINE(14);
  ben::print((ben::String("PID ") + ben::to_str(d.pid) + ben::String(": ") + ben::to_str(d.name) + ben::String(" (") + ben::to_str(d.state) + ben::String(") threads=") + ben::to_str(d.threads) + ben::String(" RSS=") + ben::to_str(core_format__kib_human(d.rss_kib))));
  BEN_TRACE_LINE(15);
  if ((!d.unit.empty())) {
    ben::print((ben::String("  unit: ") + ben::to_str(d.unit)));
  }
  BEN_TRACE_LINE(17);
  if ((!d.exe.empty())) {
    ben::print((ben::String("  exe:  ") + ben::to_str(d.exe)));
  }
  BEN_TRACE_LINE(19);
  if ((!d.cmdline.empty())) {
    ben::print((ben::String("  cmd:  ") + ben::to_str(d.cmdline)));
  }
  BEN_TRACE_LINE(21);
  if (((d.io_read_bytes > static_cast<int64_t>(0LL)) || (d.io_write_bytes > static_cast<int64_t>(0LL)))) {
    ben::print((ben::String("  io:   read=") + ben::to_str(core_format__bytes_human(d.io_read_bytes)) + ben::String(" write=") + ben::to_str(core_format__bytes_human(d.io_write_bytes))));
  }
  BEN_TRACE_LINE(23);
  ben::print((ben::String("  fds (") + ben::to_str(d.fd_count) + ben::String("):")));
  BEN_TRACE_LINE(24);
  { auto __ben_iter = d.fds;
  for (const auto& f : __ben_iter) {
    ben::print((ben::String("    fd ") + ben::to_str(f.fd) + ben::String(" [") + ben::to_str(f.kind) + ben::String("] ") + ben::to_str(f.target)));
  } }
  BEN_TRACE_LINE(26);
  if ((d.env_count > static_cast<int64_t>(0LL))) {
    ben::print((ben::String("  env (") + ben::to_str(d.env_count) + ben::String(" vars)")));
  }
}

ben::Array<int64_t> core_root__list_proc_pids() {
  BEN_TRACE_FN("core_root__list_proc_pids", "src/core_root.ben", 29);
  BEN_TRACE_LINE(30);
  ben::Array<int64_t> out;
  BEN_TRACE_LINE(31);
  auto r = fs_list_dir(ben::String("/proc"));
  BEN_TRACE_LINE(32);
  if ((!static_cast<bool>(r))) {
    return out;
  }
  BEN_TRACE_LINE(34);
  { auto __ben_iter = r.unwrap();
  for (const auto& name : __ben_iter) {
    auto p = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(name)), static_cast<int64_t>(0LL));
    if ((p > static_cast<int64_t>(0LL))) {
      out.push_back(p);
    }
  } }
  BEN_TRACE_LINE(38);
  return out;
}

ben::String core_root__helper_sample_json() {
  BEN_TRACE_FN("core_root__helper_sample_json", "src/core_root.ben", 40);
  BEN_TRACE_LINE(41);
  ben::Array<ben::String> io_pairs;
  BEN_TRACE_LINE(42);
  ben::Array<ben::String> exe_pairs;
  BEN_TRACE_LINE(43);
  { auto __ben_iter = core_root__list_proc_pids();
  for (const auto& pid : __ben_iter) {
    auto io_raw = ben::or_else(fs__read_text((ben::String("/proc/") + ben::to_str(pid) + ben::String("/io"))), ben::String(""));
    if ((!io_raw.empty())) {
      int64_t rb = static_cast<int64_t>(0LL);
      int64_t wb = static_cast<int64_t>(0LL);
      { auto __ben_iter = ben::RsValue::field_or_lines(io_raw);
      for (const auto& line : __ben_iter) {
        if (ben::str_starts_with(line, ben::String("read_bytes:"))) {
          rb = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(line, static_cast<int64_t>(11LL), static_cast<int64_t>(line.size())).trim())), static_cast<int64_t>(0LL));
        } else {
          if (ben::str_starts_with(line, ben::String("write_bytes:"))) {
            wb = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(line, static_cast<int64_t>(12LL), static_cast<int64_t>(line.size())).trim())), static_cast<int64_t>(0LL));
          }
        }
      } }
      io_pairs.push_back((ben::String("\"") + ben::to_str(pid) + ben::String("\":[") + ben::to_str(rb) + ben::String(",") + ben::to_str(wb) + ben::String("]")));
    }
    auto exe = fs__read_link((ben::String("/proc/") + ben::to_str(pid) + ben::String("/exe")));
    if ((!exe.empty())) {
      exe_pairs.push_back(ben::to_str(json__kv(ben::to_str(pid), exe)));
    }
  } }
  BEN_TRACE_LINE(57);
  ben::Array<ben::String> cool_items;
  BEN_TRACE_LINE(58);
  { auto __ben_iter = core_cooling__read_liquidctl();
  for (const auto& s : __ben_iter) {
    cool_items.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("dev"), s.dev), json__kv(ben::String("label"), s.label), json__kv(ben::String("kind"), s.kind), json__kv_int(ben::String("value"), s.value))));
  } }
  BEN_TRACE_LINE(60);
  return (ben::String("{\"io\":{") + ben::to_str(ben::str_join(io_pairs, ben::String(","))) + ben::String("},\"exe\":{") + ben::to_str(ben::str_join(exe_pairs, ben::String(","))) + ben::String("},\"cooling\":[") + ben::to_str(ben::str_join(cool_items, ben::String(","))) + ben::String("],\"net\":{},\"netSecs\":1.0}"));
}

ben::String core_root__helper_inspect_json(int64_t pid) {
  BEN_TRACE_FN("core_root__helper_inspect_json", "src/core_root.ben", 62);
  BEN_TRACE_LINE(63);
  auto d = core_inspect__inspect_pid(pid);
  BEN_TRACE_LINE(64);
  ben::Array<ben::String> fd_items;
  BEN_TRACE_LINE(65);
  { auto __ben_iter = d.fds;
  for (const auto& f : __ben_iter) {
    fd_items.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("fd"), f.fd), json__kv(ben::String("kind"), f.kind), json__kv(ben::String("target"), f.target))));
  } }
  BEN_TRACE_LINE(67);
  ben::Array<ben::String> env_items;
  BEN_TRACE_LINE(68);
  { auto __ben_iter = d.env_vars;
  for (const auto& ev : __ben_iter) {
    env_items.push_back(json__quote(ev));
  } }
  BEN_TRACE_LINE(70);
  return (ben::String("{\"pid\":") + ben::to_str(d.pid) + ben::String(",\"files\":[") + ben::to_str(ben::str_join(fd_items, ben::String(","))) + ben::String("],\"environ\":[") + ben::to_str(ben::str_join(env_items, ben::String(","))) + ben::String("]}"));
}

void core_root__helper_main() {
  BEN_TRACE_FN("core_root__helper_main", "src/core_root.ben", 73);
  BEN_TRACE_LINE(74);
  while (true) {
    auto line_raw = __ben_stdin_read_line();
    if (line_raw.empty()) {
      break;
    }
    auto line = line_raw.trim();
    if (line.empty()) {
      continue;
    }
    if ((line == ben::String("sample"))) {
      ben::print(core_root__helper_sample_json());
    } else {
      if (ben::str_starts_with(line, ben::String("inspect "))) {
        auto pid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(line, static_cast<int64_t>(8LL), static_cast<int64_t>(line.size())).trim())), static_cast<int64_t>(0LL));
        ben::print(core_root__helper_inspect_json(pid));
      } else {
        if (ben::str_starts_with(line, ben::String("signal "))) {
          auto parts = ben::str_split(ben::ben_slice(line, static_cast<int64_t>(7LL), static_cast<int64_t>(line.size())).trim(), ben::String(" "));
          if ((__ben_field_or_len(parts) >= static_cast<int64_t>(2LL))) {
            auto sig = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(parts))), static_cast<int64_t>(15LL));
            int64_t ok_cnt = static_cast<int64_t>(0LL);
            ben::Array<ben::String> errs;
            int64_t i = static_cast<int64_t>(1LL);
            while ((i < __ben_field_or_len(parts))) {
              auto pid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(parts[i])), static_cast<int64_t>(0LL));
              if ((pid > static_cast<int64_t>(0LL))) {
                if (core_actions__posix_kill(pid, sig)) {
                  ok_cnt += static_cast<int64_t>(1LL);
                } else {
                  errs.push_back(json__quote((ben::String("PID ") + ben::to_str(pid) + ben::String(": permission denied"))));
                }
              }
              i += static_cast<int64_t>(1LL);
            }
            ben::print((ben::String("{\"ok\":") + ben::to_str(ok_cnt) + ben::String(",\"errors\":[") + ben::to_str(ben::str_join(errs, ben::String(","))) + ben::String("]}")));
          } else {
            ben::print(ben::String("{\"ok\":0,\"errors\":[\"usage: signal <sig> <pid>...\"]}"));
          }
        } else {
          if (ben::str_starts_with(line, ben::String("renice "))) {
            auto parts = ben::str_split(ben::ben_slice(line, static_cast<int64_t>(7LL), static_cast<int64_t>(line.size())).trim(), ben::String(" "));
            if ((__ben_field_or_len(parts) >= static_cast<int64_t>(2LL))) {
              auto nv = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(parts))), static_cast<int64_t>(0LL));
              int64_t ok_cnt = static_cast<int64_t>(0LL);
              ben::Array<ben::String> errs;
              int64_t i = static_cast<int64_t>(1LL);
              while ((i < __ben_field_or_len(parts))) {
                auto pid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(parts[i])), static_cast<int64_t>(0LL));
                if ((pid > static_cast<int64_t>(0LL))) {
                  if (core_actions__posix_setpriority(pid, nv)) {
                    ok_cnt += static_cast<int64_t>(1LL);
                  } else {
                    errs.push_back(json__quote((ben::String("PID ") + ben::to_str(pid) + ben::String(": permission denied"))));
                  }
                }
                i += static_cast<int64_t>(1LL);
              }
              ben::print((ben::String("{\"ok\":") + ben::to_str(ok_cnt) + ben::String(",\"errors\":[") + ben::to_str(ben::str_join(errs, ben::String(","))) + ben::String("]}")));
            } else {
              ben::print(ben::String("{\"ok\":0,\"errors\":[\"usage: renice <nice> <pid>...\"]}"));
            }
          } else {
            ben::print(ben::String("{\"error\":\"unknown command\"}"));
          }
        }
      }
    }
  }
}


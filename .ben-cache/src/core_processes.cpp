#include "ben_common.hpp"

int64_t core_processes__sysconf_val(int64_t name, int64_t fallback) {
  BEN_TRACE_FN("core_processes__sysconf_val", "src/core_processes.ben", 58);
  BEN_TRACE_LINE(59);
  auto res = fallback;
  BEN_TRACE_LINE(60);
  {
    auto h = ben::ffi_dlopen(ben::String(""));
    auto fn_sc = ben::ffi_dlsym(h, ben::String("sysconf"));
    if ((fn_sc != static_cast<int64_t>(0LL))) {
      auto v = ben::ffi_call1(fn_sc, name);
      if ((v > static_cast<int64_t>(0LL))) {
        res = v;
      }
    }
  }
  BEN_TRACE_LINE(67);
  return res;
}

ProcTracker core_processes__new_tracker() {
  BEN_TRACE_FN("core_processes__new_tracker", "src/core_processes.ben", 69);
  BEN_TRACE_LINE(70);
  auto tck = core_processes__sysconf_val(static_cast<int64_t>(2LL), static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(71);
  auto pk = (core_processes__sysconf_val(static_cast<int64_t>(30LL), static_cast<int64_t>(4096LL)) / static_cast<int64_t>(1024LL));
  BEN_TRACE_LINE(72);
  if ((pk <= static_cast<int64_t>(0LL))) {
    pk = static_cast<int64_t>(4LL);
  }
  BEN_TRACE_LINE(74);
  return ProcTracker{{}, {}, {}, {}, {}, {}, {}, {}, {}, ben::move(tck), ben::move(pk), {}, {}, {}, {}, {}};
}

void core_processes__load_users(ProcTracker& tr) {
  BEN_TRACE_FN("core_processes__load_users", "src/core_processes.ben", 76);
  BEN_TRACE_LINE(77);
  if (tr.users_loaded) {
    return;
  }
  BEN_TRACE_LINE(79);
  tr.users_loaded = true;
  BEN_TRACE_LINE(80);
  auto raw = ben::or_else(fs__read_text(ben::String("/etc/passwd")), ben::String(""));
  BEN_TRACE_LINE(81);
  { auto __ben_iter = ben::RsValue::field_or_lines(raw);
  for (const auto& line : __ben_iter) {
    auto parts = ben::str_split(line, ben::String(":"));
    if ((__ben_field_or_len(parts) >= static_cast<int64_t>(3LL))) {
      auto uid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<2>(parts))), (-static_cast<int64_t>(1LL)));
      if ((uid >= static_cast<int64_t>(0LL))) {
        tr.user_uids.push_back(uid);
        tr.user_names.push_back(ben::get_idx<0>(parts));
      }
    }
  } }
}

ben::String core_processes__lookup_user(const ProcTracker& tr, int64_t uid) {
  BEN_TRACE_FN("core_processes__lookup_user", "src/core_processes.ben", 89);
  BEN_TRACE_LINE(90);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(91);
  while ((i < __ben_field_or_len(tr.user_uids))) {
    if ((tr.user_uids[i] == uid)) {
      return tr.user_names[i];
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(95);
  return ben::to_str(uid);
}

int64_t core_processes__find_pid_idx(const ben::Array<int64_t>& pids, int64_t target) {
  BEN_TRACE_FN("core_processes__find_pid_idx", "src/core_processes.ben", 97);
  BEN_TRACE_LINE(98);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(99);
  while ((i < __ben_field_or_len(pids))) {
    if ((pids[i] == target)) {
      return i;
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(103);
  return (-static_cast<int64_t>(1LL));
}

bool core_processes__is_numeric_pid(const ben::String& name) {
  BEN_TRACE_FN("core_processes__is_numeric_pid", "src/core_processes.ben", 105);
  BEN_TRACE_LINE(106);
  if (name.empty()) {
    return false;
  }
  BEN_TRACE_LINE(108);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(109);
  while ((i < __ben_field_or_len(name))) {
    auto b = ben::str_byte_at(name, i);
    if (((b < static_cast<int64_t>(48LL)) || (b > static_cast<int64_t>(57LL)))) {
      return false;
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(114);
  return true;
}

int64_t core_processes__find_first_lparen(const ben::String& s) {
  BEN_TRACE_FN("core_processes__find_first_lparen", "src/core_processes.ben", 116);
  BEN_TRACE_LINE(117);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(118);
  while ((i < __ben_field_or_len(s))) {
    if ((ben::str_byte_at(s, i) == static_cast<int64_t>(40LL))) {
      return i;
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(122);
  return (-static_cast<int64_t>(1LL));
}

int64_t core_processes__find_last_rparen(const ben::String& s) {
  BEN_TRACE_FN("core_processes__find_last_rparen", "src/core_processes.ben", 124);
  BEN_TRACE_LINE(125);
  auto i = (__ben_field_or_len(s) - static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(126);
  while ((i >= static_cast<int64_t>(0LL))) {
    if ((ben::str_byte_at(s, i) == static_cast<int64_t>(41LL))) {
      return i;
    }
    i -= static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(130);
  return (-static_cast<int64_t>(1LL));
}

ben::String core_processes__detect_container(const ben::String& cgroup_raw, const ben::Array<ben::String>& ctr_ids, const ben::Array<ben::String>& ctr_names) {
  BEN_TRACE_FN("core_processes__detect_container", "src/core_processes.ben", 132);
  BEN_TRACE_LINE(133);
  auto tag = core_containers__container_id_tag(cgroup_raw);
  BEN_TRACE_LINE(134);
  if ((!tag.empty())) {
    auto colon = ben::str_index_of(tag, ben::String(":"));
    if ((colon > static_cast<int64_t>(0LL))) {
      auto eng = ben::ben_slice(tag, static_cast<int64_t>(0LL), colon);
      auto cid = ben::ben_slice(tag, (colon + static_cast<int64_t>(1LL)), static_cast<int64_t>(tag.size()));
      int64_t i = static_cast<int64_t>(0LL);
      while ((i < __ben_field_or_len(ctr_ids))) {
        if ((ctr_ids[i] == cid)) {
          return (ben::to_str(eng) + ben::String(":") + ben::to_str(ctr_names[i]));
        }
        i += static_cast<int64_t>(1LL);
      }
      if ((__ben_field_or_len(cid) >= static_cast<int64_t>(12LL))) {
        return (ben::to_str(eng) + ben::String(":") + ben::to_str(ben::ben_slice(cid, static_cast<int64_t>(0LL), static_cast<int64_t>(12LL))));
      }
      return (ben::to_str(eng) + ben::String(":") + ben::to_str(cid));
    }
  }
  BEN_TRACE_LINE(147);
  return ben::String("");
}

bool core_processes__is_collapsed(const ben::Array<int64_t>& collapsed_pids, int64_t pid) {
  BEN_TRACE_FN("core_processes__is_collapsed", "src/core_processes.ben", 149);
  BEN_TRACE_LINE(150);
  { auto __ben_iter = collapsed_pids;
  for (const auto& cp : __ben_iter) {
    if ((cp == pid)) {
      return true;
    }
  } }
  BEN_TRACE_LINE(153);
  return false;
}

bool core_processes__compare_better(const ProcRow& a, const ProcRow& b, const ben::String& sort_key, bool sort_desc) {
  BEN_TRACE_FN("core_processes__compare_better", "src/core_processes.ben", 155);
  BEN_TRACE_LINE(156);
  if ((sort_key == ben::String("pid"))) {
    if (sort_desc) {
      return (a.pid > b.pid);
    }
    return (a.pid < b.pid);
  } else {
    if (((sort_key == ben::String("mem")) || (sort_key == ben::String("res")))) {
      if ((a.rss_kib != b.rss_kib)) {
        if (sort_desc) {
          return (a.rss_kib > b.rss_kib);
        }
        return (a.rss_kib < b.rss_kib);
      }
      return (a.pid < b.pid);
    } else {
      if ((sort_key == ben::String("io"))) {
        auto ia = (a.io_r_bps + a.io_w_bps);
        auto ib = (b.io_r_bps + b.io_w_bps);
        if ((ia != ib)) {
          if (sort_desc) {
            return (ia > ib);
          }
          return (ia < ib);
        }
        return (a.cpu_x10 > b.cpu_x10);
      } else {
        if ((sort_key == ben::String("time"))) {
          if (sort_desc) {
            return (a.ticks > b.ticks);
          }
          return (a.ticks < b.ticks);
        } else {
          if ((sort_key == ben::String("net"))) {
            if (sort_desc) {
              return (a.net_bps > b.net_bps);
            }
            return (a.net_bps < b.net_bps);
          } else {
            if ((sort_key == ben::String("user"))) {
              if (sort_desc) {
                return (a.user > b.user);
              }
              return (a.user < b.user);
            } else {
              if ((sort_key == ben::String("cmd"))) {
                if (sort_desc) {
                  return (a.cmd > b.cmd);
                }
                return (a.cmd < b.cmd);
              }
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(191);
  if ((a.cpu_x10 != b.cpu_x10)) {
    if (sort_desc) {
      return (a.cpu_x10 > b.cpu_x10);
    }
    return (a.cpu_x10 < b.cpu_x10);
  }
  BEN_TRACE_LINE(195);
  if ((a.rss_kib != b.rss_kib)) {
    return (a.rss_kib > b.rss_kib);
  }
  BEN_TRACE_LINE(197);
  return (a.pid < b.pid);
}

ben::Array<int64_t> core_processes__sort_indices(const ben::Array<ProcRow>& rows, const ben::Array<int64_t>& idxs, const ben::String& sort_key, bool sort_desc) {
  BEN_TRACE_FN("core_processes__sort_indices", "src/core_processes.ben", 199);
  BEN_TRACE_LINE(200);
  ben::Array<int64_t> out;
  BEN_TRACE_LINE(201);
  ben::Array<bool> used;
  BEN_TRACE_LINE(202);
  int64_t k = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(203);
  while ((k < __ben_field_or_len(idxs))) {
    used.push_back(false);
    k += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(206);
  int64_t pick = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(207);
  while ((pick < __ben_field_or_len(idxs))) {
    int64_t best = (-static_cast<int64_t>(1LL));
    int64_t j = static_cast<int64_t>(0LL);
    while ((j < __ben_field_or_len(idxs))) {
      if ((!used[j])) {
        if ((best < static_cast<int64_t>(0LL))) {
          best = j;
        } else {
          if (core_processes__compare_better(rows[idxs[j]], rows[idxs[best]], sort_key, sort_desc)) {
            best = j;
          }
        }
      }
      j += static_cast<int64_t>(1LL);
    }
    if ((best < static_cast<int64_t>(0LL))) {
      break;
    }
    used.set(best, true);
    out.push_back(idxs[best]);
    pick += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(222);
  return out;
}

int64_t core_processes__count_descendants(const ben::Array<ProcRow>& rows, int64_t pid) {
  BEN_TRACE_FN("core_processes__count_descendants", "src/core_processes.ben", 224);
  BEN_TRACE_LINE(225);
  int64_t total = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(226);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(227);
  while ((i < __ben_field_or_len(rows))) {
    if (((rows[i].ppid == pid) && (rows[i].pid != pid))) {
      total += (static_cast<int64_t>(1LL) + core_processes__count_descendants(rows, rows[i].pid));
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(231);
  return total;
}

void core_processes__emit_tree_dfs(const ben::Array<ProcRow>& rows, int64_t idx, int64_t depth, const ben::String& ancestor_bars, bool is_last, const ben::String& sort_key, bool sort_desc, const ben::Array<int64_t>& collapsed_pids, ben::Array<ProcRow>& out, int64_t limit) {
  BEN_TRACE_FN("core_processes__emit_tree_dfs", "src/core_processes.ben", 233);
  BEN_TRACE_LINE(234);
  if ((__ben_field_or_len(out) >= limit)) {
    return;
  }
  BEN_TRACE_LINE(236);
  auto r = rows[idx];
  BEN_TRACE_LINE(238);
  ben::Array<int64_t> kids;
  BEN_TRACE_LINE(239);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(240);
  while ((i < __ben_field_or_len(rows))) {
    if (((rows[i].ppid == r.pid) && (rows[i].pid != r.pid))) {
      kids.push_back(i);
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(244);
  r.depth = depth;
  BEN_TRACE_LINE(245);
  r.has_children = (!kids.empty());
  BEN_TRACE_LINE(246);
  r.collapsed = core_processes__is_collapsed(collapsed_pids, r.pid);
  BEN_TRACE_LINE(247);
  if ((r.collapsed && r.has_children)) {
    r.fold_count = core_processes__count_descendants(rows, r.pid);
  }
  BEN_TRACE_LINE(249);
  if ((depth == static_cast<int64_t>(0LL))) {
    r.prefix = ben::String("");
  } else {
    if (is_last) {
      r.prefix = (ben::to_str(ancestor_bars) + ben::String("└─ "));
    } else {
      r.prefix = (ben::to_str(ancestor_bars) + ben::String("├─ "));
    }
  }
  BEN_TRACE_LINE(255);
  out.push_back(r);
  BEN_TRACE_LINE(257);
  if ((r.collapsed || kids.empty())) {
    return;
  }
  BEN_TRACE_LINE(259);
  auto ordered_kids = core_processes__sort_indices(rows, kids, sort_key, sort_desc);
  BEN_TRACE_LINE(260);
  auto next_bars = ancestor_bars;
  BEN_TRACE_LINE(261);
  if ((depth > static_cast<int64_t>(0LL))) {
    if (is_last) {
      next_bars = (ben::to_str(ancestor_bars) + ben::String("   "));
    } else {
      next_bars = (ben::to_str(ancestor_bars) + ben::String("│  "));
    }
  }
  BEN_TRACE_LINE(266);
  int64_t ki = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(267);
  while ((ki < __ben_field_or_len(ordered_kids))) {
    core_processes__emit_tree_dfs(rows, ordered_kids[ki], (depth + static_cast<int64_t>(1LL)), next_bars, (ki == (__ben_field_or_len(ordered_kids) - static_cast<int64_t>(1LL))), sort_key, sort_desc, collapsed_pids, out, limit);
    if ((__ben_field_or_len(out) >= limit)) {
      return;
    }
    ki += static_cast<int64_t>(1LL);
  }
}

ben::Array<ben::String> core_processes__list_dir_entries(const ben::String& dir) {
  BEN_TRACE_FN("core_processes__list_dir_entries", "src/core_processes.ben", 273);
  BEN_TRACE_LINE(274);
  auto r = fs_list_dir(dir);
  BEN_TRACE_LINE(275);
  if (static_cast<bool>(r)) {
    return r.unwrap();
  }
  BEN_TRACE_LINE(277);
  return {};
}

ben::Array<ProcRow> core_processes__sample_processes(ProcTracker& tr, int64_t mem_total_kib, const ben::String& view, const ben::String& sort_key, bool sort_desc, const ben::String& filter_text, bool show_kernel, const ben::String& store_style, int64_t focus_pid, const ben::Array<int64_t>& collapsed_pids, int64_t limit) {
  BEN_TRACE_FN("core_processes__sample_processes", "src/core_processes.ben", 279);
  BEN_TRACE_LINE(280);
  core_processes__load_users(tr);
  BEN_TRACE_LINE(281);
  auto now_ms = ben::os_monotonic_ms(ben::Unit{});
  BEN_TRACE_LINE(282);
  if (((view == ben::String("containers")) && ((tr.ctr_ms == static_cast<int64_t>(0LL)) || ((now_ms - tr.ctr_ms) > static_cast<int64_t>(3000LL))))) {
    tr.ctr_ms = now_ms;
    ben::Array<ben::String> cids;
    ben::Array<ben::String> cnames;
    { auto __ben_iter = core_containers__query_containers();
    for (const auto& ci : __ben_iter) {
      cids.push_back(ci.id);
      cnames.push_back(ci.name);
    } }
    tr.ctr_ids = ben::move(cids);
    tr.ctr_names = ben::move(cnames);
  }
  BEN_TRACE_LINE(291);
  auto dt_ms = (now_ms - tr.last_ms);
  BEN_TRACE_LINE(292);
  if (((!tr.has_prev) || (dt_ms < static_cast<int64_t>(50LL)))) {
    dt_ms = static_cast<int64_t>(1000LL);
  }
  BEN_TRACE_LINE(294);
  tr.last_ms = ben::move(now_ms);
  BEN_TRACE_LINE(296);
  auto entries = core_processes__list_dir_entries(ben::String("/proc"));
  BEN_TRACE_LINE(297);
  auto needle = filter_text.trim().to_lower();
  BEN_TRACE_LINE(298);
  ben::Array<ProcRow> all;
  BEN_TRACE_LINE(299);
  ben::Array<int64_t> next_pids;
  BEN_TRACE_LINE(300);
  ben::Array<int64_t> next_ticks;
  BEN_TRACE_LINE(301);
  ben::Array<int64_t> next_io_r;
  BEN_TRACE_LINE(302);
  ben::Array<int64_t> next_io_w;
  BEN_TRACE_LINE(303);
  int64_t total_tasks = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(304);
  int64_t running_tasks = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(306);
  { auto __ben_iter = entries;
  for (const auto& ename : __ben_iter) {
    if ((!core_processes__is_numeric_pid(ename))) {
      continue;
    }
    auto pid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ename)), static_cast<int64_t>(0LL));
    if ((pid <= static_cast<int64_t>(0LL))) {
      continue;
    }
    auto pdir = (ben::String("/proc/") + ben::to_str(pid));
    auto stat_raw = ben::or_else(fs__read_text((ben::to_str(pdir) + ben::String("/stat"))), ben::String(""));
    if (stat_raw.empty()) {
      continue;
    }
    auto rp = core_processes__find_last_rparen(stat_raw);
    if (((rp < static_cast<int64_t>(2LL)) || ((rp + static_cast<int64_t>(2LL)) >= __ben_field_or_len(stat_raw)))) {
      continue;
    }
    auto lp = core_processes__find_first_lparen(stat_raw);
    auto proc_name = ename;
    if (((lp >= static_cast<int64_t>(0LL)) && ((lp + static_cast<int64_t>(1LL)) < rp))) {
      proc_name = ben::ben_slice(stat_raw, (lp + static_cast<int64_t>(1LL)), rp);
    }
    auto after = ben::ben_slice(stat_raw, (rp + static_cast<int64_t>(2LL)), static_cast<int64_t>(stat_raw.size())).trim();
    auto sf = ben::str_split(after, ben::String(" "));
    if ((__ben_field_or_len(sf) < static_cast<int64_t>(22LL))) {
      continue;
    }
    auto state = ben::get_idx<0>(sf);
    auto ppid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<1>(sf))), static_cast<int64_t>(0LL));
    auto utime = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(sf[static_cast<int64_t>(11LL)])), static_cast<int64_t>(0LL));
    auto stime = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(sf[static_cast<int64_t>(12LL)])), static_cast<int64_t>(0LL));
    auto ni = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(sf[static_cast<int64_t>(16LL)])), static_cast<int64_t>(0LL));
    auto threads = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(sf[static_cast<int64_t>(17LL)])), static_cast<int64_t>(1LL));
    auto virt_bytes = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(sf[static_cast<int64_t>(20LL)])), static_cast<int64_t>(0LL));
    auto rss_pages = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(sf[static_cast<int64_t>(21LL)])), static_cast<int64_t>(0LL));
    auto rss_kib = (rss_pages * tr.page_kib);
    auto virt_kib = (virt_bytes / static_cast<int64_t>(1024LL));
    auto ticks = (utime + stime);
    total_tasks += static_cast<int64_t>(1LL);
    if ((state == ben::String("R"))) {
      running_tasks += static_cast<int64_t>(1LL);
    }
    int64_t uid = static_cast<int64_t>(0LL);
    auto st_raw = ben::or_else(fs__read_text((ben::to_str(pdir) + ben::String("/status"))), ben::String(""));
    { auto __ben_iter = ben::RsValue::field_or_lines(st_raw);
    for (const auto& line : __ben_iter) {
      if (ben::str_starts_with(line, ben::String("Uid:"))) {
        { auto __ben_iter = ben::str_split(ben::ben_slice(line, static_cast<int64_t>(4LL), static_cast<int64_t>(line.size())).trim(), ben::String("\t"));
        for (const auto& tok : __ben_iter) {
          if ((!tok.empty())) {
            uid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(tok.trim())), static_cast<int64_t>(0LL));
            break;
          }
        } }
        break;
      }
    } }
    int64_t cur_io_r = static_cast<int64_t>(0LL);
    int64_t cur_io_w = static_cast<int64_t>(0LL);
    auto io_raw = ben::or_else(fs__read_text((ben::to_str(pdir) + ben::String("/io"))), ben::String(""));
    if ((!io_raw.empty())) {
      { auto __ben_iter = ben::RsValue::field_or_lines(io_raw);
      for (const auto& line : __ben_iter) {
        if (ben::str_starts_with(line, ben::String("read_bytes:"))) {
          cur_io_r = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(line, static_cast<int64_t>(11LL), static_cast<int64_t>(line.size())).trim())), static_cast<int64_t>(0LL));
        } else {
          if (ben::str_starts_with(line, ben::String("write_bytes:"))) {
            cur_io_w = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(line, static_cast<int64_t>(12LL), static_cast<int64_t>(line.size())).trim())), static_cast<int64_t>(0LL));
          }
        }
      } }
    }
    next_pids.push_back(pid);
    next_ticks.push_back(ticks);
    next_io_r.push_back(cur_io_r);
    next_io_w.push_back(cur_io_w);
    int64_t cpu_x10 = static_cast<int64_t>(0LL);
    int64_t io_r_bps = static_cast<int64_t>(0LL);
    int64_t io_w_bps = static_cast<int64_t>(0LL);
    auto pidx = core_processes__find_pid_idx(tr.prev_pids, pid);
    if ((tr.has_prev && (pidx >= static_cast<int64_t>(0LL)))) {
      auto d_ticks = (ticks - tr.prev_ticks[pidx]);
      if ((d_ticks > static_cast<int64_t>(0LL))) {
        auto denom = (dt_ms * tr.clk_tck);
        if ((denom > static_cast<int64_t>(0LL))) {
          cpu_x10 = ((d_ticks * static_cast<int64_t>(1000000LL)) / denom);
        }
      }
      auto dr = (cur_io_r - tr.prev_io_r[pidx]);
      auto dw = (cur_io_w - tr.prev_io_w[pidx]);
      if ((dr > static_cast<int64_t>(0LL))) {
        io_r_bps = ((dr * static_cast<int64_t>(1000LL)) / dt_ms);
      }
      if ((dw > static_cast<int64_t>(0LL))) {
        io_w_bps = ((dw * static_cast<int64_t>(1000LL)) / dt_ms);
      }
    }
    int64_t mem_x10 = static_cast<int64_t>(0LL);
    if (((mem_total_kib > static_cast<int64_t>(0LL)) && (rss_kib > static_cast<int64_t>(0LL)))) {
      mem_x10 = ((rss_kib * static_cast<int64_t>(1000LL)) / mem_total_kib);
    }
    auto raw_cmd = ben::or_else(fs__read_text((ben::to_str(pdir) + ben::String("/cmdline"))), ben::String("")).trim();
    auto is_kthread = ((((rss_kib == static_cast<int64_t>(0LL)) && raw_cmd.empty()) || (pid == static_cast<int64_t>(2LL))) || (ppid == static_cast<int64_t>(2LL)));
    if ((is_kthread && (!show_kernel))) {
      continue;
    }
    auto cmd = proc_name;
    if (is_kthread) {
      cmd = (ben::String("[") + ben::to_str(proc_name) + ben::String("]"));
    } else {
      if ((!raw_cmd.empty())) {
        cmd = core_command__format_cmdline(raw_cmd, store_style);
      }
    }
    auto user = core_processes__lookup_user(tr, uid);
    auto container = ben::String("");
    if ((view == ben::String("containers"))) {
      auto cg = ben::or_else(fs__read_text((ben::to_str(pdir) + ben::String("/cgroup"))), ben::String(""));
      container = core_processes__detect_container(cg, tr.ctr_ids, tr.ctr_names);
      if (container.empty()) {
        continue;
      }
    }
    if ((!needle.empty())) {
      auto pid_s = ben::to_str(pid);
      if ((((((!ben::contains_any(cmd.to_lower(), needle)) && (!ben::contains_any(proc_name.to_lower(), needle))) && (!ben::contains_any(user.to_lower(), needle))) && (!ben::contains_any(pid_s, needle))) && (!ben::contains_any(container.to_lower(), needle)))) {
        continue;
      }
    }
    all.push_back(ProcRow{pid, ppid, uid, user, proc_name, cmd, state, threads, ni, rss_kib, virt_kib, cpu_x10, mem_x10, core_format__pct_x10(cpu_x10), core_format__pct_x10(mem_x10), io_r_bps, io_w_bps, {}, is_kthread, container, {}, {}, {}, {}, {}, ticks});
  } }
  BEN_TRACE_LINE(439);
  tr.prev_pids = ben::move(next_pids);
  BEN_TRACE_LINE(440);
  tr.prev_ticks = ben::move(next_ticks);
  BEN_TRACE_LINE(441);
  tr.prev_io_r = ben::move(next_io_r);
  BEN_TRACE_LINE(442);
  tr.prev_io_w = ben::move(next_io_w);
  BEN_TRACE_LINE(443);
  tr.has_prev = true;
  BEN_TRACE_LINE(444);
  tr.total_tasks = total_tasks;
  BEN_TRACE_LINE(445);
  tr.running_tasks = running_tasks;
  BEN_TRACE_LINE(448);
  if (((view == ben::String("tree")) && needle.empty())) {
    ben::Array<int64_t> roots;
    if ((focus_pid > static_cast<int64_t>(0LL))) {
      int64_t fi = static_cast<int64_t>(0LL);
      while ((fi < __ben_field_or_len(all))) {
        if ((all[fi].pid == focus_pid)) {
          roots.push_back(fi);
          break;
        }
        fi += static_cast<int64_t>(1LL);
      }
    }
    if (roots.empty()) {
      int64_t i = static_cast<int64_t>(0LL);
      while ((i < __ben_field_or_len(all))) {
        auto pp = all[i].ppid;
        auto has_parent = false;
        if (((pp > static_cast<int64_t>(0LL)) && (pp != all[i].pid))) {
          int64_t j = static_cast<int64_t>(0LL);
          while ((j < __ben_field_or_len(all))) {
            if ((all[j].pid == pp)) {
              has_parent = true;
              break;
            }
            j += static_cast<int64_t>(1LL);
          }
        }
        if ((!has_parent)) {
          roots.push_back(i);
        }
        i += static_cast<int64_t>(1LL);
      }
    }
    auto ordered_roots = core_processes__sort_indices(all, roots, sort_key, sort_desc);
    ben::Array<ProcRow> tree_out;
    int64_t ri = static_cast<int64_t>(0LL);
    while ((ri < __ben_field_or_len(ordered_roots))) {
      core_processes__emit_tree_dfs(all, ordered_roots[ri], static_cast<int64_t>(0LL), ben::String(""), (ri == (__ben_field_or_len(ordered_roots) - static_cast<int64_t>(1LL))), sort_key, sort_desc, collapsed_pids, tree_out, limit);
      if ((__ben_field_or_len(tree_out) >= limit)) {
        break;
      }
      ri += static_cast<int64_t>(1LL);
    }
    return tree_out;
  }
  BEN_TRACE_LINE(483);
  ben::Array<int64_t> all_idxs;
  BEN_TRACE_LINE(484);
  int64_t k = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(485);
  while ((k < __ben_field_or_len(all))) {
    all_idxs.push_back(k);
    k += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(488);
  ben::Array<ProcRow> out;
  BEN_TRACE_LINE(489);
  ben::Array<bool> used;
  BEN_TRACE_LINE(490);
  int64_t u = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(491);
  while ((u < __ben_field_or_len(all))) {
    used.push_back(false);
    u += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(494);
  int64_t pick = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(495);
  while (((pick < limit) && (pick < __ben_field_or_len(all)))) {
    int64_t best = (-static_cast<int64_t>(1LL));
    int64_t j = static_cast<int64_t>(0LL);
    while ((j < __ben_field_or_len(all))) {
      if ((!used[j])) {
        if ((best < static_cast<int64_t>(0LL))) {
          best = j;
        } else {
          if (core_processes__compare_better(all[j], all[best], sort_key, sort_desc)) {
            best = j;
          }
        }
      }
      j += static_cast<int64_t>(1LL);
    }
    if ((best < static_cast<int64_t>(0LL))) {
      break;
    }
    used.set(best, true);
    out.push_back(all[best]);
    pick += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(510);
  return out;
}

ben::Array<ProcRow> core_processes__read_processes(const ben::String& sort_key, const ben::String& filter_text, const ben::String& store_style, int64_t limit) {
  BEN_TRACE_FN("core_processes__read_processes", "src/core_processes.ben", 516);
  BEN_TRACE_LINE(517);
  auto tr = core_processes__new_tracker();
  BEN_TRACE_LINE(518);
  return ProcTracker__sample_procs(tr, static_cast<int64_t>(1LL), ben::String("flat"), sort_key, true, filter_text, false, store_style, static_cast<int64_t>(0LL), {}, limit);
}


#include "ben_common.hpp"

RefreshResult do_refresh(const Engine& eng, const ben::String& view, const ben::String& sort_key, bool sort_desc, const ben::String& filter, bool kernel, const ben::String& store, int64_t focus, const ben::Array<int64_t>& collapsed, int64_t dpid) {
  BEN_TRACE_FN("do_refresh", "src/main.ben", 22);
  BEN_TRACE_LINE(23);
  auto bg_eng = eng;
  BEN_TRACE_LINE(24);
  auto snap = Engine__sample_all(bg_eng, view, sort_key, sort_desc, filter, kernel, store, focus, collapsed, static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(25);
  auto det = ProcDetail{static_cast<int64_t>(0LL), {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}};
  BEN_TRACE_LINE(26);
  if ((dpid > static_cast<int64_t>(0LL))) {
    det = core_inspect__inspect_pid(dpid);
  }
  BEN_TRACE_LINE(28);
  return RefreshResult{ben::move(bg_eng), ben::move(snap), dpid, ben::move(det)};
}

void spawn_refresh(const ben::Channel<RefreshResult>& ch, const ben::AtomicI64& done_flag, const Engine& eng, const ben::String& view, const ben::String& sort_key, bool sort_desc, const ben::String& filter, bool kernel, const ben::String& store, int64_t focus, const ben::Array<int64_t>& collapsed, int64_t dpid) {
  BEN_TRACE_FN("spawn_refresh", "src/main.ben", 34);
  BEN_TRACE_LINE(35);
  (void)(ben::spawn_task([=]() mutable { auto res = do_refresh(eng, view, sort_key, sort_desc, filter, kernel, store, focus, collapsed, dpid);
ch.send(res);
done_flag.store(static_cast<int64_t>(1LL));
ui__ui_wake_ui();
return ben::Unit{};
}));
  BEN_TRACE_LINE(41);
  ben::Unit{};
}

ben::String control_file_path() {
  BEN_TRACE_FN("control_file_path", "src/main.ben", 43);
  BEN_TRACE_LINE(44);
  auto rt = ben::or_else(ben::env_get(ben::String("XDG_RUNTIME_DIR")), ben::String("/tmp"));
  BEN_TRACE_LINE(45);
  return (ben::to_str(rt) + ben::String("/treetop/ben_toggle"));
}

bool has_flag(const ben::Array<ben::String>& args, const ben::String& flag) {
  BEN_TRACE_FN("has_flag", "src/main.ben", 47);
  BEN_TRACE_LINE(48);
  { auto __ben_iter = args;
  for (const auto& a : __ben_iter) {
    if ((a == flag)) {
      return true;
    }
  } }
  BEN_TRACE_LINE(51);
  return false;
}


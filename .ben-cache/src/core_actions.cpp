#include "ben_common.hpp"

ben::Array<SignalDef> core_actions__signal_list() {
  BEN_TRACE_FN("core_actions__signal_list", "src/core_actions.ben", 10);
  BEN_TRACE_LINE(11);
  return ben::make_arr_or_tup(SignalDef{static_cast<int64_t>(15LL), ben::String("TERM"), ben::String("Terminate gracefully")}, SignalDef{static_cast<int64_t>(9LL), ben::String("KILL"), ben::String("Force kill")}, SignalDef{static_cast<int64_t>(1LL), ben::String("HUP"), ben::String("Hangup / reload")}, SignalDef{static_cast<int64_t>(2LL), ben::String("INT"), ben::String("Interrupt")}, SignalDef{static_cast<int64_t>(3LL), ben::String("QUIT"), ben::String("Quit")}, SignalDef{static_cast<int64_t>(19LL), ben::String("STOP"), ben::String("Pause process")}, SignalDef{static_cast<int64_t>(18LL), ben::String("CONT"), ben::String("Resume process")}, SignalDef{static_cast<int64_t>(10LL), ben::String("USR1"), ben::String("User signal 1")}, SignalDef{static_cast<int64_t>(12LL), ben::String("USR2"), ben::String("User signal 2")}, SignalDef{static_cast<int64_t>(6LL), ben::String("ABRT"), ben::String("Abort")}, SignalDef{static_cast<int64_t>(14LL), ben::String("ALRM"), ben::String("Alarm")}, SignalDef{static_cast<int64_t>(28LL), ben::String("WINCH"), ben::String("Window change")});
}

ben::String core_actions__signal_name(int64_t sig) {
  BEN_TRACE_FN("core_actions__signal_name", "src/core_actions.ben", 26);
  BEN_TRACE_LINE(27);
  { auto __ben_iter = core_actions__signal_list();
  for (const auto& s : __ben_iter) {
    if ((s.num == sig)) {
      return s.name;
    }
  } }
  BEN_TRACE_LINE(30);
  return ben::to_str(sig);
}

bool core_actions__posix_kill(int64_t pid, int64_t sig) {
  BEN_TRACE_FN("core_actions__posix_kill", "src/core_actions.ben", 32);
  BEN_TRACE_LINE(33);
  auto ok = false;
  BEN_TRACE_LINE(34);
  {
    auto h = ben::ffi_dlopen(ben::String(""));
    auto fn_k = ben::ffi_dlsym(h, ben::String("kill"));
    if ((fn_k != static_cast<int64_t>(0LL))) {
      auto rc = (ben::ffi_call2(fn_k, pid, sig) & static_cast<int64_t>(4294967295LL));
      ok = (rc == static_cast<int64_t>(0LL));
    }
  }
  BEN_TRACE_LINE(40);
  return ok;
}

bool core_actions__posix_setpriority(int64_t pid, int64_t nice_val) {
  BEN_TRACE_FN("core_actions__posix_setpriority", "src/core_actions.ben", 42);
  BEN_TRACE_LINE(43);
  auto ok = false;
  BEN_TRACE_LINE(44);
  {
    auto h = ben::ffi_dlopen(ben::String(""));
    auto fn_sp = ben::ffi_dlsym(h, ben::String("setpriority"));
    if ((fn_sp != static_cast<int64_t>(0LL))) {
      auto rc = (ben::ffi_call3(fn_sp, static_cast<int64_t>(0LL), pid, nice_val) & static_cast<int64_t>(4294967295LL));
      ok = (rc == static_cast<int64_t>(0LL));
    }
  }
  BEN_TRACE_LINE(50);
  return ok;
}

ben::String core_actions__send_signal(int64_t pid, int64_t sig) {
  BEN_TRACE_FN("core_actions__send_signal", "src/core_actions.ben", 52);
  BEN_TRACE_LINE(53);
  if ((((pid <= static_cast<int64_t>(1LL)) && (sig != static_cast<int64_t>(18LL))) && (sig != static_cast<int64_t>(19LL)))) {
    return (ben::String("Refusing to signal PID ") + ben::to_str(pid));
  }
  BEN_TRACE_LINE(55);
  auto sname = core_actions__signal_name(sig);
  BEN_TRACE_LINE(56);
  if (core_actions__posix_kill(pid, sig)) {
    return (ben::String("SIG") + ben::to_str(sname) + ben::String(" sent to PID ") + ben::to_str(pid));
  }
  BEN_TRACE_LINE(58);
  return (ben::String("Failed to send SIG") + ben::to_str(sname) + ben::String(" to PID ") + ben::to_str(pid) + ben::String(" (permission denied or exited)"));
}

ben::String core_actions__renice(int64_t pid, int64_t nice_val) {
  BEN_TRACE_FN("core_actions__renice", "src/core_actions.ben", 60);
  BEN_TRACE_LINE(61);
  if (core_actions__posix_setpriority(pid, nice_val)) {
    return (ben::String("Set nice=") + ben::to_str(nice_val) + ben::String(" on PID ") + ben::to_str(pid));
  }
  BEN_TRACE_LINE(63);
  return (ben::String("Failed to set nice=") + ben::to_str(nice_val) + ben::String(" on PID ") + ben::to_str(pid) + ben::String(" (permission denied)"));
}


#include "ben_common.hpp"

ben::String autostart__config_home() {
  BEN_TRACE_FN("autostart__config_home", "src/autostart.ben", 6);
  BEN_TRACE_LINE(7);
  return ben::or_else(ben::env_get(ben::String("XDG_CONFIG_HOME")), (ben::to_str(ben::or_else(ben::env_get(ben::String("HOME")), ben::String("/tmp"))) + ben::String("/.config")));
}

ben::String autostart__data_home() {
  BEN_TRACE_FN("autostart__data_home", "src/autostart.ben", 9);
  BEN_TRACE_LINE(10);
  return ben::or_else(ben::env_get(ben::String("XDG_DATA_HOME")), (ben::to_str(ben::or_else(ben::env_get(ben::String("HOME")), ben::String("/tmp"))) + ben::String("/.local/share")));
}

ben::String autostart__entry_path() {
  BEN_TRACE_FN("autostart__entry_path", "src/autostart.ben", 12);
  BEN_TRACE_LINE(13);
  return (ben::to_str(autostart__config_home()) + ben::String("/autostart/com.benwbooth.treetop.desktop"));
}

ben::String autostart__launch_command() {
  BEN_TRACE_FN("autostart__launch_command", "src/autostart.ben", 15);
  BEN_TRACE_LINE(16);
  auto launcher = (ben::to_str(autostart__data_home()) + ben::String("/applications/com.benwbooth.treetop.desktop"));
  BEN_TRACE_LINE(17);
  if (fs__path_exists(launcher)) {
    auto raw = ben::or_else(fs__read_text(launcher), ben::String(""));
    if (ben::contains_any(raw, ben::String("X-Devloop=true"))) {
      { auto __ben_iter = ben::RsValue::field_or_lines(raw);
      for (const auto& line : __ben_iter) {
        if (ben::str_starts_with(line, ben::String("Exec="))) {
          auto cmd = ben::ben_slice(line, static_cast<int64_t>(5LL), static_cast<int64_t>(line.size())).trim();
          if ((ben::str_ends_with(cmd, ben::String(" %U")) || ben::str_ends_with(cmd, ben::String(" %u")))) {
            cmd = ben::ben_slice(cmd, static_cast<int64_t>(0LL), (__ben_field_or_len(cmd) - static_cast<int64_t>(3LL)));
          }
          return cmd;
        }
      } }
    }
  }
  BEN_TRACE_LINE(26);
  auto found = ben::String("");
  BEN_TRACE_LINE(27);
  auto path_str = ben::or_else(ben::env_get(ben::String("PATH")), ben::String("/usr/bin:/bin"));
  BEN_TRACE_LINE(28);
  { auto __ben_iter = ben::str_split(path_str, ben::String(":"));
  for (const auto& d : __ben_iter) {
    auto cand = (ben::to_str(d) + ben::String("/treetop"));
    if (fs__path_exists(cand)) {
      found = cand;
      break;
    }
  } }
  BEN_TRACE_LINE(33);
  if ((!found.empty())) {
    return found;
  }
  BEN_TRACE_LINE(35);
  return ben::String("treetop");
}

bool autostart__tray_widget_present() {
  BEN_TRACE_FN("autostart__tray_widget_present", "src/autostart.ben", 37);
  BEN_TRACE_LINE(38);
  auto desk = ben::or_else(ben::env_get(ben::String("XDG_CURRENT_DESKTOP")), ben::String(""));
  BEN_TRACE_LINE(39);
  auto parts = ben::str_split(desk, ben::String(":"));
  BEN_TRACE_LINE(40);
  if (((__ben_field_or_len(parts) == static_cast<int64_t>(0LL)) || (ben::get_idx<0>(parts).to_lower() != ben::String("kde")))) {
    return false;
  }
  BEN_TRACE_LINE(42);
  auto rc = (ben::to_str(autostart__config_home()) + ben::String("/plasma-org.kde.plasma.desktop-appletsrc"));
  BEN_TRACE_LINE(43);
  if ((!fs__path_exists(rc))) {
    return false;
  }
  BEN_TRACE_LINE(45);
  auto raw = ben::or_else(fs__read_text(rc), ben::String(""));
  BEN_TRACE_LINE(46);
  { auto __ben_iter = ben::RsValue::field_or_lines(raw);
  for (const auto& line : __ben_iter) {
    if ((ben::str_starts_with(line, ben::String("extraItems=")) && ben::contains_any(line, ben::String("com.benwbooth.treetop")))) {
      return true;
    }
  } }
  BEN_TRACE_LINE(49);
  return false;
}

bool autostart__enabled() {
  BEN_TRACE_FN("autostart__enabled", "src/autostart.ben", 51);
  BEN_TRACE_LINE(52);
  auto p = autostart__entry_path();
  BEN_TRACE_LINE(53);
  if ((!fs__path_exists(p))) {
    return false;
  }
  BEN_TRACE_LINE(55);
  auto raw = ben::or_else(fs__read_text(p), ben::String(""));
  BEN_TRACE_LINE(56);
  { auto __ben_iter = ben::RsValue::field_or_lines(raw);
  for (const auto& line : __ben_iter) {
    if ((line.trim() == ben::String("Hidden=true"))) {
      return false;
    }
  } }
  BEN_TRACE_LINE(59);
  return true;
}

ben::String autostart__set_enabled(bool on) {
  BEN_TRACE_FN("autostart__set_enabled", "src/autostart.ben", 61);
  BEN_TRACE_LINE(62);
  auto p = autostart__entry_path();
  BEN_TRACE_LINE(63);
  if ((!on)) {
    (void)(fs__remove_file(p));
    return ben::String("treetop won't start at login");
  }
  BEN_TRACE_LINE(66);
  auto cmd = autostart__launch_command();
  BEN_TRACE_LINE(67);
  auto entry = (ben::String("[Desktop Entry]\nType=Application\nName=treetop\nComment=System monitor in the tray\nExec=") + ben::to_str(cmd) + ben::String(" --hidden\nIcon=treetop\nTerminal=false\nX-GNOME-Autostart-enabled=true\nX-KDE-autostart-phase=2"));
  BEN_TRACE_LINE(78);
  (void)(fs__mkdir_p((ben::to_str(autostart__config_home()) + ben::String("/autostart"))));
  BEN_TRACE_LINE(79);
  (void)(fs__write_text(p, entry));
  BEN_TRACE_LINE(80);
  return ben::String("treetop will start in the tray at login");
}


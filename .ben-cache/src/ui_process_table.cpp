#include "ben_common.hpp"

ben::String ui_process_table__hdr_title(const ben::String& label, const ben::String& key, const ben::String& cur_key, bool desc) {
  BEN_TRACE_FN("ui_process_table__hdr_title", "src/ui_process_table.ben", 8);
  BEN_TRACE_LINE(9);
  if ((key != cur_key)) {
    return label;
  }
  BEN_TRACE_LINE(11);
  if (desc) {
    return (ben::to_str(label) + ben::String(" ▾"));
  }
  BEN_TRACE_LINE(13);
  return (ben::to_str(label) + ben::String(" ▴"));
}

bool ui_process_table__is_hidden(const ben::Array<ben::String>& hidden, const ben::String& key) {
  BEN_TRACE_FN("ui_process_table__is_hidden", "src/ui_process_table.ben", 15);
  BEN_TRACE_LINE(16);
  { auto __ben_iter = hidden;
  for (const auto& h : __ben_iter) {
    if ((h == key)) {
      return true;
    }
  } }
  BEN_TRACE_LINE(19);
  return false;
}

Color ui_process_table__col_tint_bg(const ben::String& key, bool tint, const Color& base) {
  BEN_TRACE_FN("ui_process_table__col_tint_bg", "src/ui_process_table.ben", 21);
  BEN_TRACE_LINE(22);
  if ((!tint)) {
    return base;
  }
  BEN_TRACE_LINE(24);
  if ((key == ben::String("cpu"))) {
    return ui__rgba(static_cast<int64_t>(67LL), static_cast<int64_t>(201LL), static_cast<int64_t>(107LL), static_cast<int64_t>(14LL));
  }
  BEN_TRACE_LINE(26);
  if (((key == ben::String("mem")) || (key == ben::String("rss")))) {
    return ui__rgba(static_cast<int64_t>(214LL), static_cast<int64_t>(178LL), static_cast<int64_t>(62LL), static_cast<int64_t>(12LL));
  }
  BEN_TRACE_LINE(28);
  if ((key == ben::String("io"))) {
    return ui__rgba(static_cast<int64_t>(79LL), static_cast<int64_t>(179LL), static_cast<int64_t>(217LL), static_cast<int64_t>(12LL));
  }
  BEN_TRACE_LINE(30);
  return base;
}

El ui_process_table__col_header_el(const ben::String& key, int64_t w, const ben::String& sort_key, bool sort_desc) {
  BEN_TRACE_FN("ui_process_table__col_header_el", "src/ui_process_table.ben", 32);
  BEN_TRACE_LINE(33);
  if ((key == ben::String("pid"))) {
    return ui__Label(ui_process_table__hdr_title(ben::String("PID"), ben::String("pid"), sort_key, sort_desc), static_cast<int64_t>(11LL), true, true, w, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), ui__rgb(static_cast<int64_t>(176LL), static_cast<int64_t>(184LL), static_cast<int64_t>(196LL)), ben::String("sort:pid"));
  }
  BEN_TRACE_LINE(35);
  if ((key == ben::String("user"))) {
    return ui__Label(ui_process_table__hdr_title(ben::String("USER"), ben::String("user"), sort_key, sort_desc), static_cast<int64_t>(11LL), true, true, w, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(176LL), static_cast<int64_t>(184LL), static_cast<int64_t>(196LL)), ben::String("sort:user"));
  }
  BEN_TRACE_LINE(37);
  if ((key == ben::String("state"))) {
    return ui__Label(ben::String("S"), static_cast<int64_t>(11LL), true, true, w, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), ui__rgb(static_cast<int64_t>(176LL), static_cast<int64_t>(184LL), static_cast<int64_t>(196LL)), ben::String(""));
  }
  BEN_TRACE_LINE(39);
  if ((key == ben::String("cpu"))) {
    return ui__Label(ui_process_table__hdr_title(ben::String("CPU%"), ben::String("cpu"), sort_key, sort_desc), static_cast<int64_t>(11LL), true, true, w, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), ui__rgb(static_cast<int64_t>(67LL), static_cast<int64_t>(201LL), static_cast<int64_t>(107LL)), ben::String("sort:cpu"));
  }
  BEN_TRACE_LINE(41);
  if ((key == ben::String("mem"))) {
    return ui__Label(ui_process_table__hdr_title(ben::String("MEM%"), ben::String("mem"), sort_key, sort_desc), static_cast<int64_t>(11LL), true, true, w, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), ui__rgb(static_cast<int64_t>(214LL), static_cast<int64_t>(178LL), static_cast<int64_t>(62LL)), ben::String("sort:mem"));
  }
  BEN_TRACE_LINE(43);
  if ((key == ben::String("rss"))) {
    return ui__Label(ben::String("RES"), static_cast<int64_t>(11LL), true, true, w, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), ui__rgb(static_cast<int64_t>(214LL), static_cast<int64_t>(178LL), static_cast<int64_t>(62LL)), ben::String("sort:mem"));
  }
  BEN_TRACE_LINE(45);
  if ((key == ben::String("io"))) {
    return ui__Label(ui_process_table__hdr_title(ben::String("I/O"), ben::String("io"), sort_key, sort_desc), static_cast<int64_t>(11LL), true, true, w, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), ui__rgb(static_cast<int64_t>(79LL), static_cast<int64_t>(179LL), static_cast<int64_t>(217LL)), ben::String("sort:io"));
  }
  BEN_TRACE_LINE(47);
  return ui__Label(ui_process_table__hdr_title(ben::String("COMMAND"), ben::String("cmd"), sort_key, sort_desc), static_cast<int64_t>(11LL), true, true, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(176LL), static_cast<int64_t>(184LL), static_cast<int64_t>(196LL)), ben::String("sort:cmd"));
}

El ui_process_table__col_cell_el(const ProcRow& p, const ben::String& key, int64_t w, const ben::String& view, bool tint, const Color& base_bg, const Color& text_fg) {
  BEN_TRACE_FN("ui_process_table__col_cell_el", "src/ui_process_table.ben", 49);
  BEN_TRACE_LINE(50);
  auto bg_c = ui_process_table__col_tint_bg(key, tint, base_bg);
  BEN_TRACE_LINE(51);
  if ((key == ben::String("pid"))) {
    return ui__Label(ben::to_str(p.pid), static_cast<int64_t>(11LL), false, true, w, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), ui__rgb(static_cast<int64_t>(140LL), static_cast<int64_t>(168LL), static_cast<int64_t>(188LL)), ben::String(""));
  }
  BEN_TRACE_LINE(53);
  if ((key == ben::String("user"))) {
    return ui__Label(p.user, static_cast<int64_t>(11LL), false, true, w, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(186LL), static_cast<int64_t>(192LL), static_cast<int64_t>(204LL)), ben::String(""));
  }
  BEN_TRACE_LINE(55);
  if ((key == ben::String("state"))) {
    auto sfg = ui__rgb(static_cast<int64_t>(150LL), static_cast<int64_t>(156LL), static_cast<int64_t>(168LL));
    if ((p.state == ben::String("R"))) {
      sfg = ui__rgb(static_cast<int64_t>(67LL), static_cast<int64_t>(201LL), static_cast<int64_t>(107LL));
    }
    return ui__Label(p.state, static_cast<int64_t>(11LL), false, true, w, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), sfg, ben::String(""));
  }
  BEN_TRACE_LINE(60);
  if ((key == ben::String("cpu"))) {
    auto cpu_fg = ui__rgb(static_cast<int64_t>(150LL), static_cast<int64_t>(218LL), static_cast<int64_t>(168LL));
    if ((p.cpu_x10 >= static_cast<int64_t>(500LL))) {
      cpu_fg = ui__rgb(static_cast<int64_t>(235LL), static_cast<int64_t>(110LL), static_cast<int64_t>(95LL));
    } else {
      if ((p.cpu_x10 >= static_cast<int64_t>(100LL))) {
        cpu_fg = ui__rgb(static_cast<int64_t>(67LL), static_cast<int64_t>(201LL), static_cast<int64_t>(107LL));
      } else {
        if ((p.cpu_x10 == static_cast<int64_t>(0LL))) {
          cpu_fg = ui__rgb(static_cast<int64_t>(118LL), static_cast<int64_t>(126LL), static_cast<int64_t>(136LL));
        }
      }
    }
    return ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), w, static_cast<int64_t>(0LL), static_cast<int64_t>(3LL), tint, bg_c, ben::String(""), [&]() { auto _v0 = ui__Label((ben::to_str(p.cpu) + ben::String("%")), static_cast<int64_t>(11LL), (p.cpu_x10 >= static_cast<int64_t>(100LL)), true, w, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), cpu_fg, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  }
  BEN_TRACE_LINE(71);
  if ((key == ben::String("mem"))) {
    auto mem_fg = ui__rgb(static_cast<int64_t>(224LL), static_cast<int64_t>(198LL), static_cast<int64_t>(112LL));
    if ((p.mem_x10 == static_cast<int64_t>(0LL))) {
      mem_fg = ui__rgb(static_cast<int64_t>(118LL), static_cast<int64_t>(126LL), static_cast<int64_t>(136LL));
    }
    return ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), w, static_cast<int64_t>(0LL), static_cast<int64_t>(3LL), tint, bg_c, ben::String(""), [&]() { auto _v0 = ui__Label((ben::to_str(p.mem) + ben::String("%")), static_cast<int64_t>(11LL), false, true, w, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), mem_fg, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  }
  BEN_TRACE_LINE(78);
  if ((key == ben::String("rss"))) {
    auto mem_fg = ui__rgb(static_cast<int64_t>(224LL), static_cast<int64_t>(198LL), static_cast<int64_t>(112LL));
    if ((p.mem_x10 == static_cast<int64_t>(0LL))) {
      mem_fg = ui__rgb(static_cast<int64_t>(118LL), static_cast<int64_t>(126LL), static_cast<int64_t>(136LL));
    }
    return ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), w, static_cast<int64_t>(0LL), static_cast<int64_t>(3LL), tint, bg_c, ben::String(""), [&]() { auto _v0 = ui__Label(core_format__kib_human(p.rss_kib), static_cast<int64_t>(11LL), false, true, w, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), mem_fg, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  }
  BEN_TRACE_LINE(85);
  if ((key == ben::String("io"))) {
    auto io_tot = (p.io_r_bps + p.io_w_bps);
    auto io_str = ben::String("—");
    auto io_fg = ui__rgb(static_cast<int64_t>(110LL), static_cast<int64_t>(118LL), static_cast<int64_t>(128LL));
    if ((io_tot > static_cast<int64_t>(0LL))) {
      io_str = core_format__rate_human(io_tot);
      io_fg = ui__rgb(static_cast<int64_t>(79LL), static_cast<int64_t>(179LL), static_cast<int64_t>(217LL));
    }
    return ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), w, static_cast<int64_t>(0LL), static_cast<int64_t>(3LL), tint, bg_c, ben::String(""), [&]() { auto _v0 = ui__Label(io_str, static_cast<int64_t>(11LL), false, true, w, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), io_fg, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  }
  BEN_TRACE_LINE(97);
  auto cmd_disp = p.cmd;
  BEN_TRACE_LINE(98);
  auto cmd_act = ben::String("");
  BEN_TRACE_LINE(99);
  if ((view == ben::String("tree"))) {
    auto fold = ben::String("");
    if (p.has_children) {
      cmd_act = (ben::String("proc:toggle:") + ben::to_str(p.pid));
      if (p.collapsed) {
        if ((p.fold_count > static_cast<int64_t>(0LL))) {
          fold = (ben::String("▸ ×") + ben::to_str(p.fold_count) + ben::String(" "));
        } else {
          fold = ben::String("▸ ");
        }
      } else {
        fold = ben::String("▾ ");
      }
    }
    cmd_disp = (ben::to_str(p.prefix) + ben::to_str(fold) + ben::to_str(p.cmd));
  } else {
    if (((view == ben::String("containers")) && (!p.container.empty()))) {
      cmd_disp = (ben::String("[") + ben::to_str(p.container) + ben::String("] ") + ben::to_str(p.cmd));
    }
  }
  BEN_TRACE_LINE(114);
  auto cmd_fg = text_fg;
  BEN_TRACE_LINE(115);
  if (p.kernel) {
    cmd_fg = ui__rgb(static_cast<int64_t>(136LL), static_cast<int64_t>(154LL), static_cast<int64_t>(176LL));
  } else {
    if ((p.cpu_x10 >= static_cast<int64_t>(50LL))) {
      cmd_fg = ui__rgb(static_cast<int64_t>(138LL), static_cast<int64_t>(222LL), static_cast<int64_t>(160LL));
    }
  }
  BEN_TRACE_LINE(119);
  return ui__Label(cmd_disp, static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), cmd_fg, cmd_act);
}

El ui_process_table__render(const ben::Array<ProcRow>& procs, const ben::String& sort_key, bool sort_desc, int64_t selected_pid, const ben::String& view, int64_t scroll_y, int64_t viewport_h, const ben::Array<ben::String>& col_order, const ben::Array<int64_t>& col_widths, const ben::Array<ben::String>& hidden_cols, bool tint_columns) {
  BEN_TRACE_FN("ui_process_table__render", "src/ui_process_table.ben", 121);
  BEN_TRACE_LINE(122);
  auto t = ui__breeze_theme();
  BEN_TRACE_LINE(124);
  ben::Array<El> hdr_ch;
  BEN_TRACE_LINE(125);
  int64_t ci = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(126);
  while ((ci < __ben_field_or_len(col_order))) {
    auto key = col_order[ci];
    if ((!ui_process_table__is_hidden(hidden_cols, key))) {
      int64_t cw = static_cast<int64_t>(66LL);
      if ((ci < __ben_field_or_len(col_widths))) {
        cw = col_widths[ci];
      }
      hdr_ch.push_back(ui_process_table__col_header_el(key, cw, sort_key, sort_desc));
    }
    ci += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(134);
  auto cols_btn_lbl = ben::String("Columns");
  BEN_TRACE_LINE(135);
  if ((!hidden_cols.empty())) {
    cols_btn_lbl = (ben::String("Cols (") + ben::to_str(__ben_field_or_len(hidden_cols)) + ben::String(" hid)"));
  }
  BEN_TRACE_LINE(137);
  hdr_ch.push_back(ui__Button(cols_btn_lbl, static_cast<int64_t>(98LL), static_cast<int64_t>(18LL), static_cast<int64_t>(4LL), static_cast<int64_t>(5LL), static_cast<int64_t>(10LL), true, false, true, true, ui__rgb(static_cast<int64_t>(48LL), static_cast<int64_t>(52LL), static_cast<int64_t>(60LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("menu:toggle_columns")));
  BEN_TRACE_LINE(139);
  ben::Array<El> table_ch = [&]() { auto _v0 = ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(4LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(4LL), true, t.panel, ben::String(""), hdr_ch); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(143);
  if (procs.empty()) {
    table_ch.push_back(ui__Label(ben::String("No matching processes."), static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui__rgb(static_cast<int64_t>(146LL), static_cast<int64_t>(152LL), static_cast<int64_t>(162LL)), ben::String("")));
  } else {
    auto row_h = static_cast<int64_t>(22LL);
    auto table_scroll = (scroll_y - static_cast<int64_t>(340LL));
    if ((table_scroll < static_cast<int64_t>(0LL))) {
      table_scroll = static_cast<int64_t>(0LL);
    }
    auto first = ui__ui_listview_first_row(table_scroll, row_h);
    auto last = ui__ui_listview_last_row(table_scroll, viewport_h, row_h, __ben_field_or_len(procs));
    if ((first > static_cast<int64_t>(0LL))) {
      table_ch.push_back(ui__ui_listview_top_spacer(first, row_h));
    }
    auto visible = ben::ben_slice(procs, first, last);
    int64_t ri = ben::move(first);
    { auto __ben_iter = visible;
    for (const auto& p : __ben_iter) {
      auto is_sel = (p.pid == selected_pid);
      auto row_bg = ui__rgb(static_cast<int64_t>(28LL), static_cast<int64_t>(31LL), static_cast<int64_t>(36LL));
      if (is_sel) {
        row_bg = ui__rgba(static_cast<int64_t>(41LL), static_cast<int64_t>(121LL), static_cast<int64_t>(216LL), static_cast<int64_t>(120LL));
      } else {
        if (((ri % static_cast<int64_t>(2LL)) == static_cast<int64_t>(1LL))) {
          row_bg = ui__rgb(static_cast<int64_t>(33LL), static_cast<int64_t>(36LL), static_cast<int64_t>(42LL));
        }
      }
      ben::Array<El> row_ch;
      int64_t cj = static_cast<int64_t>(0LL);
      while ((cj < __ben_field_or_len(col_order))) {
        auto ckey = col_order[cj];
        if ((!ui_process_table__is_hidden(hidden_cols, ckey))) {
          int64_t cw = static_cast<int64_t>(66LL);
          if ((cj < __ben_field_or_len(col_widths))) {
            cw = col_widths[cj];
          }
          row_ch.push_back(ui_process_table__col_cell_el(p, ckey, cw, view, tint_columns, row_bg, t.text));
        }
        cj += static_cast<int64_t>(1LL);
      }
      row_ch.push_back(ui__Button(ben::String("Info"), static_cast<int64_t>(44LL), static_cast<int64_t>(18LL), static_cast<int64_t>(4LL), static_cast<int64_t>(5LL), static_cast<int64_t>(10LL), true, false, true, true, ui__rgb(static_cast<int64_t>(48LL), static_cast<int64_t>(52LL), static_cast<int64_t>(60LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("proc:inspect:") + ben::to_str(p.pid))));
      row_ch.push_back(ui__Button(ben::String("TERM"), static_cast<int64_t>(48LL), static_cast<int64_t>(18LL), static_cast<int64_t>(4LL), static_cast<int64_t>(5LL), static_cast<int64_t>(10LL), true, false, true, true, ui__rgb(static_cast<int64_t>(136LL), static_cast<int64_t>(48LL), static_cast<int64_t>(48LL)), false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("sig:15:") + ben::to_str(p.pid))));
      table_ch.push_back(ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(2LL), static_cast<int64_t>(21LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(4LL), true, row_bg, (ben::String("proc:select:") + ben::to_str(p.pid)), row_ch));
      ri += static_cast<int64_t>(1LL);
    } }
    if ((last < __ben_field_or_len(procs))) {
      table_ch.push_back(ui__ui_listview_bottom_spacer(last, __ben_field_or_len(procs), row_h));
    }
  }
  BEN_TRACE_LINE(182);
  return ui__Card(static_cast<int64_t>(6LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), ui__rgb(static_cast<int64_t>(28LL), static_cast<int64_t>(31LL), static_cast<int64_t>(36LL)), t.border, ben::String(""), table_ch);
}


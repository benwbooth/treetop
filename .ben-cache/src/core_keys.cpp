#include "ben_common.hpp"

ben::String core_keys__help_text() {
  BEN_TRACE_FN("core_keys__help_text", "src/core_keys.ben", 4);
  BEN_TRACE_LINE(5);
  return ben::String("treetop — Live System & Process Monitor\n\nSpace / Z   Hold / resume live process list\nt / F5      Toggle tree vs flat list view\nc           Toggle Containers view\ng           Toggle GPU detail view\nK           Toggle kernel threads\nm / r       Toggle meters / Resources section\n1           Combine / split per-core CPU meters\n/ / F3      Filter processes (Esc clears)\nP / M / T   Sort by CPU% / MEM% / TIME+\nEnter / i   Inspect selected process details\nf / F       Focus / unfocus selected process subtree\nF9 / k      Open signal picker (SIGTERM / SIGKILL / ...)\nF7 / F8     Renice selected process (-1 / +1)\n* / _       Expand all / collapse all tree branches\nq / Esc     Close dialog or quit");
}


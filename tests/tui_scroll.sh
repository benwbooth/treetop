#!/usr/bin/env bash
# Exercise the actual TUI on a private tmux PTY using SGR wheel reports.
set -euo pipefail
binary=$(realpath "${1:?Usage: tests/tui_scroll.sh /path/to/treetop-tui}")
work=$(mktemp -d)
terminal() { tmux -f /dev/null -S "$work/socket" "$@"; }
trap 'terminal kill-server 2>/dev/null || true; rm -rf "$work"' EXIT
# The pane shell expands its own HOME and positional argument.
# shellcheck disable=SC2016
terminal new-session -d -x 126 -y 43 env HOME="$work" XDG_CONFIG_HOME="$work" \
  bash -c '"$1" && touch "$HOME/done"' bash "$binary"

# Locate the table dynamically because the meters vary with the machine.
for _ in {1..100}; do
  read -r row first seventh < <(terminal capture-pane -p | awk '
    $1 == "PID" && $2 == "USER" { header = NR }
    header && NR == header + 1 { first = $1 }
    header && NR == header + 7 { seventh = $1 }
    END { print header + 1, first, seventh }
  ')
  if [[ $first =~ ^[0-9]+$ && $seventh =~ ^[0-9]+$ ]]; then break; fi
  sleep .05
done
[[ $first =~ ^[0-9]+$ && $seventh =~ ^[0-9]+$ ]] || { echo "Missing process rows"; exit 1; }

wait_for_pid() {
  for _ in {1..50}; do
    observed=$(terminal capture-pane -p | awk -v row="$row" 'NR == row {print $1}')
    if [[ $observed == "$1" ]]; then return 0; fi
    sleep .02
  done
  echo "Expected PID $1 at top, saw $observed"
  exit 1
}
down=$'\e[<65;25;'"$row"M
up=$'\e[<64;25;'"$row"M
terminal send-keys -l "$down"
wait_for_pid "$seventh"
terminal send-keys -l "$up"
wait_for_pid "$first"

# Alternate directions so even a short process list stays away from the end.
# A redraw per report leaves the final keystroke behind seconds of backlog.
burst=""
for _ in {1..130}; do burst+="$down$up"; done
terminal send-keys -l "${burst}q"
for _ in {1..100}; do
  if [[ -f $work/done ]]; then echo "Wheel motion and queued quit passed"; exit 0; fi
  sleep .02
done
echo "Quit stalled behind 260 wheel reports"
exit 1

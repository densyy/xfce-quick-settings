#!/bin/sh
set -eu
cd "$(dirname "$0")/.."

fail=0
bad() { echo "REGRESS: $1"; fail=1; }

if awk '/^wifi_show_page/,/^}/' src/qs-wifi.c | grep -q "wifi_enabled_sync ("; then
  bad "M01: wifi_enabled_sync voltou a wifi_show_page"
fi

if awk '/^set_brightness_percent/,/^}/' src/qs-brightness.c | grep -q "run_command ("; then
  bad "M02: run_command voltou a set_brightness_percent"
fi

if grep -rn "g_thread_new *(" src/ --include='*.c' | grep -q .; then
  bad "M08: g_thread_new encontrado em src/"
fi

if grep -rln "g_spawn_command_line_sync" src/ --include='*.c' \
  | grep -qv -e "qs-util.c" -e "qs-wifi.c"; then
  bad "g_spawn_command_line_sync fora de qs-util.c/qs-wifi.c"
fi

if grep -rn "atoi *(" src/ --include='*.c' --include='*.h' | grep -q .; then
  bad "M11: atoi encontrado em src/"
fi

if grep -rn "system *(\|popen *(" src/ --include='*.c' | grep -q .; then
  bad "system()/popen() em src/"
fi

grep -q "X-XFCE-Internal=false" install/common/desktop.sh \
  || bad "desktop sem X-XFCE-Internal=false"
grep -q "X-XFCE-Unique=true" install/common/desktop.sh \
  || bad "desktop sem X-XFCE-Unique=true"

grep -q "\-Wconversion" build/build.sh \
  || bad "build sem -Wconversion"

if [ "$fail" -eq 0 ]; then
  echo "regress: OK"
else
  echo "regress: FALHOU"
fi
exit "$fail"

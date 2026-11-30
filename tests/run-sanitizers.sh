#!/bin/sh
set -eu
cd "$(dirname "$0")/.."

PKGS="gtk+-3.0 libxfce4panel-2.0 libxfce4ui-2 libxfce4util-1.0 sqlite3"
SAN="-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer"
CFLAGS_S="-Wall -Wextra -Wconversion -Isrc -Itests -g -std=gnu11 ${SAN} $(pkg-config --cflags ${PKGS})"
LIBS_S="$(pkg-config --libs ${PKGS}) -lsqlite3 ${SAN}"

pass=0
fail=0
failed=""
for t in tests/test-*.c; do
  case "$t" in
    *test-perf.c) continue ;;
  esac
  name=$(basename "$t" .c)
  bin="tests/${name}-san"
  echo "== sanitizers: ${name} =="
  if cc ${CFLAGS_S} -o "$bin" "$t" src/*.c ${LIBS_S} > "/tmp/san-${name}.log" 2>&1; then
    leakcheck=detect_leaks=1
    case "$name" in
      test-audio-amixer|test-audio-flow|test-audio-none|test-audio-wpctl|\
      test-bluetooth-flow|test-brightness-flow|test-cache|test-display-nav|\
      test-e2e|test-lifecycle|test-monitor-power|test-net|test-nightlight|\
      test-notify-flow|test-plugin|test-popup|test-power-flow|test-session-actions|\
      test-sysmon-flow|test-theme|test-ui|test-wifi-flow|test-wifi-security|test-wifi-tile)
        leakcheck=detect_leaks=0 ;;
    esac
    if env ASAN_OPTIONS=${leakcheck}:halt_on_error=1 \
             UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1 \
             "./$bin" > "/tmp/san-${name}-run.log" 2>&1; then
        echo "PASS: ${name}"
        pass=$((pass + 1))
        rm -f "$bin"
      else
        echo "FALHOU (runtime): ${name} — ver /tmp/san-${name}-run.log"
        fail=$((fail + 1))
        failed="${failed} ${name}"
        rm -f "$bin"
      fi
    else
      echo "FALHOU (build): ${name} — ver /tmp/san-${name}.log"
      fail=$((fail + 1))
      failed="${failed} ${name}(build)"
    fi
done

echo ""
echo "sanitizers ok: ${pass}, com falha: ${fail}${failed}"
[ "$fail" -eq 0 ]

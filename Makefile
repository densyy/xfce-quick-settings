PKGS = gtk+-3.0 libxfce4panel-2.0 libxfce4ui-2 libxfce4util-1.0 sqlite3
CFLAGS_QS = -Wall -Wextra -Wconversion -g -std=gnu11 -fPIC -O2 -shared -D_FORTIFY_SOURCE=3
SRCS = $(wildcard src/*.c)

.PHONY: build analyze cppcheck smoke test lint build-matrix spawn-budget sanitizers coverage clean

build:
	sh build/build.sh

analyze:
	gcc -fanalyzer $(CFLAGS_QS) -o /tmp/quicksettings-analyze.so $(SRCS) \
	  $(shell pkg-config --cflags $(PKGS)) $(shell pkg-config --libs $(PKGS)) -lsqlite3

cppcheck:
	@command -v cppcheck >/dev/null 2>&1 && \
	  cppcheck --enable=warning,performance,portability --std=c11 -q src/ || \
	  echo "cppcheck não encontrado no PATH — alvo pulado"

smoke: build
	sh scripts/smoke.sh

test: build
	sh tests/run-tests.sh && sh tests/test-regress.sh

lint:
	sh tests/test-lint.sh

build-matrix:
	sh tests/test-build.sh

spawn-budget:
	sh tests/test-spawn-budget.sh

sanitizers:
	sh tests/run-sanitizers.sh

coverage:
	sh tests/run-coverage.sh

clean:
	rm -f build/libquicksettings.so
	find tests -maxdepth 1 -type f -name 'test-*' \
	  ! -name '*.c' ! -name '*.sh' ! -name '*.md' -delete
	find . -path ./.git -prune -o \
	  \( -name '*.gcda' -o -name '*.gcno' -o -name '*.gcov' \) \
	  -exec rm -f {} +

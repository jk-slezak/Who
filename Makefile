CC ?= cc
WARNINGS = -std=c11 -Wall -Wextra -Wpedantic -Werror
CFLAGS ?= -O2
SANITIZERS = -g -fsanitize=address,undefined -fno-sanitize-recover=all
TEST_BINARIES = who-sanitized groups-test-growing-buffer groups-test-large-buffer

who: who.c Makefile
	$(CC) $(WARNINGS) $(CFLAGS) -o $@ who.c

who-sanitized: who.c Makefile
	$(CC) $(WARNINGS) $(SANITIZERS) -o $@ who.c

groups-test-growing-buffer: tests/groups_test.c who.c Makefile
	$(CC) $(WARNINGS) $(SANITIZERS) -DINITIAL_GROUPS_CAPACITY=1 -o $@ tests/groups_test.c

groups-test-large-buffer: tests/groups_test.c who.c Makefile
	$(CC) $(WARNINGS) $(SANITIZERS) -DINITIAL_GROUPS_CAPACITY=65536 -o $@ tests/groups_test.c

check: who $(TEST_BINARIES)
	sh tests/check.sh

clean:
	rm -f who $(TEST_BINARIES)

.PHONY: check clean

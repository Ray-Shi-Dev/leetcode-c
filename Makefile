# make test             build every problem with ASan + UBSan and run it
# make test CC=clang    same with clang
# make valgrind         run the tests again under Valgrind (no sanitizers)

CC      ?= cc
# LeetCode's C templates declare constructors as `Foo *fooCreate()`, which
# clang -Wpedantic reports as a missing prototype; that one is switched off.
WARN    := -Wall -Wextra -Wpedantic -Wshadow -Wno-strict-prototypes -Werror
SAN     := -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer
CFLAGS  := -std=c11 -g -O1 $(WARN) -Iinclude

PROBLEMS := $(sort $(wildcard problems/*))
BINS     := $(PROBLEMS:problems/%=build/%)

.PHONY: test valgrind clean

test: $(BINS)
	@for b in $(BINS); do ./$$b || exit 1; done

build/%: problems/%/test.c problems/%/solution.c $(wildcard include/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SAN) -Iproblems/$* $< -o $@

valgrind:
	@mkdir -p build/vg
	@for p in $(PROBLEMS); do n=$${p#problems/}; \
	  $(CC) $(CFLAGS) -I$$p $$p/test.c -o build/vg/$$n || exit 1; \
	  valgrind -q --error-exitcode=1 --leak-check=full build/vg/$$n || exit 1; \
	done

clean:
	rm -rf build

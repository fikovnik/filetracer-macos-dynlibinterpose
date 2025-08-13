ARCHS         := -arch arm64 -arch arm64e

LIBNAME       := libfiletracer.dylib
BINNAME       := filetracer
TESTNAME      := test

LIBSRC        := libfiletracer.c
BINSRC        := filetracer.cpp
TESTSRC       := test.c

CFLAGS_COMMON := -O2 -g
CXXFLAGS      := -std=c++17 $(CFLAGS_COMMON)
CFLAGS        := $(CFLAGS_COMMON)
LDFLAGS_LIB   := -dynamiclib

.PHONY: all
all: $(LIBNAME) $(BINNAME) $(TESTNAME)

$(LIBNAME): $(LIBSRC)
	clang $(CFLAGS) -fvisibility=hidden $(ARCHS) $(LDFLAGS_LIB) -o $@ $<

$(BINNAME): $(BINSRC)
	clang++ $(CXXFLAGS) -o $@ $<

$(TESTNAME): $(TESTSRC)
	clang $(CFLAGS) -o $@ $<

.PHONY: clean
clean:
	rm -f $(LIBNAME) $(BINNAME) $(TESTNAME)


PROGRAM := soyboomer
BINDIR := $(HOME)/.local/bin
LINK := $(BINDIR)/$(PROGRAM)
SOURCES := $(wildcard src/*.c)
HEADERS := $(wildcard src/*.h vendor/*.h)
VERSION ?= $(if $(wildcard .git),$(shell git rev-parse HEAD 2>/dev/null || echo unknown),unknown)

.PHONY: all install uninstall clean
all: $(PROGRAM)

$(PROGRAM): $(SOURCES) $(HEADERS) vendor/libraylib.a Makefile
	$(CC) $(CPPFLAGS) -Ivendor -DVERSION='"$(VERSION)"' \
		-std=c23 -Wall -Wextra -Wpedantic -ggdb -O3 -flto -fPIE \
		-fcf-protection=full -fstack-protector-strong -fno-omit-frame-pointer \
		$(CFLAGS) $(SOURCES) $(LDFLAGS) vendor/libraylib.a -lglfw -lm $(LDLIBS) -o $@

install: $(PROGRAM)
	mkdir -p "$(BINDIR)"
	@if [ "$$(readlink "$(LINK)")" != "$(CURDIR)/$(PROGRAM)" ]; then \
		ln -sT "$(CURDIR)/$(PROGRAM)" "$(LINK)"; \
	fi

uninstall:
	@if [ "$$(readlink "$(LINK)")" = "$(CURDIR)/$(PROGRAM)" ]; then \
		unlink "$(LINK)"; \
	elif [ -e "$(LINK)" ] || [ -L "$(LINK)" ]; then \
		echo "Refusing to remove unrelated file at $(LINK)" >&2; exit 1; \
	fi

clean:
	rm -f $(PROGRAM)

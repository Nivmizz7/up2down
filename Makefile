CC ?= gcc
CFLAGS ?= -Wall -Wextra -Wpedantic -O2 -std=c17
LDFLAGS ?=

BINDIR := bin
SRCDIR := src

TARGETS := $(BINDIR)/up2down $(BINDIR)/down2up

# Common source files
COMMON_OBJS := $(BINDIR)/transform.o $(BINDIR)/fileops.o

all: $(TARGETS)

$(BINDIR):
	mkdir -p $(BINDIR)

$(BINDIR)/%.o: $(SRCDIR)/%.c | $(BINDIR)
	$(CC) $(CFLAGS) -c -o $@ $<

$(BINDIR)/up2down: $(BINDIR)/up2down.o $(COMMON_OBJS) | $(BINDIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(BINDIR)/down2up: $(BINDIR)/down2up.o $(COMMON_OBJS) | $(BINDIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

install: $(TARGETS)
	install -D -m 0755 $(BINDIR)/up2down $(DESTDIR)/usr/local/bin/up2down
	install -D -m 0755 $(BINDIR)/down2up $(DESTDIR)/usr/local/bin/down2up

uninstall:
	rm -f $(DESTDIR)/usr/local/bin/up2down
	rm -f $(DESTDIR)/usr/local/bin/down2up

clean:
	rm -rf $(BINDIR)

check: all
	@echo "Testing up2down..."
	@echo "hello WORLD" > /tmp/test_up2down.txt
	@./$(BINDIR)/up2down /tmp/test_up2down.txt
	@grep -q "HELLO WORLD" /tmp/test_up2down.txt && echo "✓ up2down works" || echo "✗ up2down failed"
	
	@echo "Testing down2up..."
	@echo "HELLO World" > /tmp/test_down2up.txt
	@./$(BINDIR)/down2up /tmp/test_down2up.txt
	@grep -q "hello world" /tmp/test_down2up.txt && echo "✓ down2up works" || echo "✗ down2up failed"
	
	@rm -f /tmp/test_up2down.txt /tmp/test_down2up.txt

.PHONY: all install uninstall clean check

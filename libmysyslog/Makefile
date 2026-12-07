CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11
BUILD = ../build
PACKAGE = libmysyslog
VERSION = 1.0-1
ARCH = $(shell dpkg --print-architecture)
STAGE = $(BUILD)/stage/$(PACKAGE)
DEB = $(BUILD)/packages/$(PACKAGE)_$(VERSION)_$(ARCH).deb
TARGET = $(BUILD)/libmysyslog.so

.PHONY: all clean deb
all: $(TARGET)

$(TARGET): mysyslog.c mysyslog.h
	mkdir -p $(BUILD)
	$(CC) -I../libmysyslog $(CFLAGS) -fPIC -shared -Wl,-soname,libmysyslog.so -Wl,-rpath,'$$ORIGIN:/usr/lib/mysyslog' -o $@ $< -ldl

deb: all
	rm -rf $(STAGE)
	mkdir -p $(STAGE)/DEBIAN $(BUILD)/packages
	sed 's/^Architecture: ARCH$$/Architecture: $(ARCH)/' control > $(STAGE)/DEBIAN/control
	install -Dm755 $(TARGET) $(STAGE)/usr/lib/mysyslog/libmysyslog.so
	install -Dm644 mysyslog.h $(STAGE)/usr/include/mysyslog.h
	find $(STAGE) -type d -exec chmod g-s {} +
	dpkg-deb --root-owner-group --build $(STAGE) $(DEB)

clean:
	rm -f $(TARGET) $(DEB)
	rm -rf $(STAGE)

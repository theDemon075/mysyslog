CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11
BUILD = ../build
PACKAGE = libmysyslog-json
VERSION = 1.0-1
ARCH = $(shell dpkg --print-architecture)
STAGE = $(BUILD)/stage/$(PACKAGE)
DEB = $(BUILD)/packages/$(PACKAGE)_$(VERSION)_$(ARCH).deb
TARGET = $(BUILD)/libmysyslog-json.so

.PHONY: all clean deb
all: $(TARGET)

$(TARGET): json.c ../libmysyslog/mysyslog.h
	mkdir -p $(BUILD)
	$(CC) -I../libmysyslog $(CFLAGS) $$(pkg-config --cflags json-c) -fPIC -shared -o $@ $< $$(pkg-config --libs json-c)

deb: all
	rm -rf $(STAGE)
	mkdir -p $(STAGE)/DEBIAN $(BUILD)/packages
	sed 's/^Architecture: ARCH$$/Architecture: $(ARCH)/' control > $(STAGE)/DEBIAN/control
	install -Dm755 $(TARGET) $(STAGE)/usr/lib/mysyslog/libmysyslog-json.so
	find $(STAGE) -type d -exec chmod g-s {} +
	dpkg-deb --root-owner-group --build $(STAGE) $(DEB)

clean:
	rm -f $(TARGET) $(DEB)
	rm -rf $(STAGE)

CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11
BUILD = ../build
PACKAGE = mysyslog-client
VERSION = 1.0-1
ARCH = $(shell dpkg --print-architecture)
STAGE = $(BUILD)/stage/$(PACKAGE)
DEB = $(BUILD)/packages/$(PACKAGE)_$(VERSION)_$(ARCH).deb
TARGET = $(BUILD)/mysyslog-client

.PHONY: all clean deb
all: $(TARGET)

$(BUILD)/libmysyslog.so: ../libmysyslog/mysyslog.c ../libmysyslog/mysyslog.h
	$(MAKE) -C ../libmysyslog all
$(TARGET): client.c ../libmysyslog/mysyslog.h $(BUILD)/libmysyslog.so
	mkdir -p $(BUILD)
	$(CC) -I../libmysyslog $(CFLAGS) -o $@ $< -L$(BUILD) -lmysyslog -Wl,-rpath,'$$ORIGIN:/usr/lib/mysyslog'

deb: all
	rm -rf $(STAGE)
	mkdir -p $(STAGE)/DEBIAN $(BUILD)/packages
	sed 's/^Architecture: ARCH$$/Architecture: $(ARCH)/' control > $(STAGE)/DEBIAN/control
	install -Dm755 $(TARGET) $(STAGE)/usr/bin/mysyslog-client
	find $(STAGE) -type d -exec chmod g-s {} +
	dpkg-deb --root-owner-group --build $(STAGE) $(DEB)

clean:
	rm -f $(TARGET) $(DEB)
	rm -rf $(STAGE)

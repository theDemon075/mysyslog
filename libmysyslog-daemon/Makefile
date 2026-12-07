CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11
BUILD = ../build
PACKAGE = mysyslog-daemon
VERSION = 1.0-1
ARCH = $(shell dpkg --print-architecture)
STAGE = $(BUILD)/stage/$(PACKAGE)
DEB = $(BUILD)/packages/$(PACKAGE)_$(VERSION)_$(ARCH).deb
TARGET = $(BUILD)/mysyslog-daemon

.PHONY: all clean deb
all: $(TARGET)

$(BUILD)/libmysyslog.so: ../libmysyslog/mysyslog.c ../libmysyslog/mysyslog.h
	$(MAKE) -C ../libmysyslog all
$(TARGET): daemon.c ../libmysyslog/mysyslog.h $(BUILD)/libmysyslog.so
	mkdir -p $(BUILD)
	$(CC) -I../libmysyslog $(CFLAGS) -o $@ $< -L$(BUILD) -lmysyslog -Wl,-rpath,'$$ORIGIN:/usr/lib/mysyslog'

deb: all
	rm -rf $(STAGE)
	mkdir -p $(STAGE)/DEBIAN $(BUILD)/packages
	sed 's/^Architecture: ARCH$$/Architecture: $(ARCH)/' control > $(STAGE)/DEBIAN/control
	install -Dm755 $(TARGET) $(STAGE)/usr/bin/mysyslog-daemon
	install -Dm644 mysyslog.cfg $(STAGE)/etc/mysyslog/mysyslog.cfg
	install -Dm644 mysyslog-daemon.service $(STAGE)/usr/lib/systemd/system/mysyslog-daemon.service
	printf '%s\n' /etc/mysyslog/mysyslog.cfg > $(STAGE)/DEBIAN/conffiles
	install -m755 postinst prerm postrm $(STAGE)/DEBIAN/
	find $(STAGE) -type d -exec chmod g-s {} +
	dpkg-deb --root-owner-group --build $(STAGE) $(DEB)

clean:
	rm -f $(TARGET) $(DEB)
	rm -rf $(STAGE)

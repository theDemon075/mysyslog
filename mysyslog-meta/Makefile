CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11
BUILD = ../build
PACKAGE = mysyslog-meta
VERSION = 1.0-1
ARCH = all
STAGE = $(BUILD)/stage/$(PACKAGE)
DEB = $(BUILD)/packages/$(PACKAGE)_$(VERSION)_$(ARCH).deb
TARGET = 

.PHONY: all clean deb
all: $(TARGET)


deb: all
	rm -rf $(STAGE)
	mkdir -p $(STAGE)/DEBIAN $(BUILD)/packages
	sed 's/^Architecture: ARCH$$/Architecture: $(ARCH)/' control > $(STAGE)/DEBIAN/control
	find $(STAGE) -type d -exec chmod g-s {} +
	dpkg-deb --root-owner-group --build $(STAGE) $(DEB)

clean:
	rm -f $(TARGET) $(DEB)
	rm -rf $(STAGE)

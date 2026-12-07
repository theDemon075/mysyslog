MODULES = libmysyslog libmysyslog-text libmysyslog-json libmysyslog-client libmysyslog-daemon mysyslog-meta
.PHONY: all clean deb repo test $(MODULES) mysyslog-client mysyslog-daemon
all: $(MODULES)
$(MODULES):
	$(MAKE) -C $@ all
libmysyslog-client libmysyslog-daemon: libmysyslog
mysyslog-client: libmysyslog-client
mysyslog-daemon: libmysyslog-daemon
clean:
	for module in $(MODULES); do $(MAKE) -C $$module clean || exit 1; done
	rm -rf build repo
deb: all
	for module in $(MODULES); do $(MAKE) -C $$module deb || exit 1; done
repo: deb
	mkdir -p repo
	cp build/packages/*.deb repo/
	cd repo && dpkg-scanpackages . /dev/null > Packages
	gzip -n -kf repo/Packages
test: all
	bash tests/test.sh

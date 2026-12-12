CC = gcc

PREFIX ?= /usr
SBINDIR ?= $(PREFIX)/sbin
SYSTEMDDIR ?= $(PREFIX)/lib/systemd/system

CFLAGS = `pkg-config --cflags gio-2.0 libnm libandroid-properties` -Iinclude
LDFLAGS = `pkg-config --libs gio-2.0 libnm libandroid-properties`

SOURCES = src/usb-config.c \
          src/isodrive.c \
          src/utils.c

OBJECTS := $(SOURCES:.c=.o)
TARGET := usb-config

.PHONY: all clean install uninstall

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJECTS) $(TARGET)

install: all
	install -Dm755 $(TARGET) $(DESTDIR)$(SBINDIR)/$(TARGET)
	install -Dm644 data/usb-config.service $(DESTDIR)$(SYSTEMDDIR)/usb-config.service
	install -Dm644 data/io.FuriOS.USBConfig.conf $(DESTDIR)$(PREFIX)/share/dbus-1/system.d/io.FuriOS.USBConfig.conf
	install -Dm644 data/io.FuriOS.USBConfig.xml $(DESTDIR)$(PREFIX)/share/dbus-1/interfaces/io.FuriOS.USBConfig.xml
	install -Dm644 data/70-usb-config.rules $(DESTDIR)$(PREFIX)/lib/udev/rules.d/70-usb-config-accessory.rules

uninstall:
	rm -f $(DESTDIR)$(SBINDIR)/$(TARGET)
	rm -f $(DESTDIR)$(SYSTEMDDIR)/usb-config.service
	rm -f $(DESTDIR)$(PREFIX)/share/dbus-1/system.d/io.FuriOS.USBConfig.conf
	rm -f $(DESTDIR)$(PREFIX)/share/dbus-1/interfaces/io.FuriOS.USBConfig.xml
	rm -f $(DESTDIR)$(PREFIX)/lib/udev/rules.d/70-usb-config.rules

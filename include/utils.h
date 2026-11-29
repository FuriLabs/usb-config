/**
 * SPDX-License-Identifier: GPL-3.0
 * Copyright (C) 2026 Bardia Moshiri <bardia@furilabs.com>
 */

#ifndef UTILS_H
#define UTILS_H

#include <gio/gio.h>
#include <stdbool.h>

#define CONFIGFS "/sys/kernel/config"
#define USBGADGET CONFIGFS "/usb_gadget"
#define GADGETDIR USBGADGET "/g1"
#define CONFIGNAME "c.1"
#define RNDISCONFIG "rndis.usb0"
#define RNDISBAMCONFIG "rndis_bam.rndis"
#define MTPCONFIG "mtp.gs0"
#define MASS_STORAGE "mass_storage.0"
#define ACCESSORYCONFIG "accessory.usb0"
#define ACMCONFIG "acm.0"

#define USB_CONFIG_CACHE_DIR "/var/cache/usb-config"
#define USB_CONFIG_CACHE_FILE "/var/cache/usb-config/usb-config.cfg"

#define ANDROID0_SYSFS_ENABLE "/sys/devices/virtual/android_usb/android0/enable"
#define ANDROID0_SYSFS_IMG_FILE "/sys/devices/virtual/android_usb/android0/f_mass_storage/lun/file"
#define ANDROID0_SYSFS_FEATURES "/sys/devices/virtual/android_usb/android0/functions"

#define IDVENDOR "0x2717"
#define IDPRODUCT "0xFF20"
#define BCDDEVICE "0x0223"
#define BCDUSB "0x0200"

#define MTP_USB "/dev/mtp_usb"

#define TYPEC_PORT_PATH "/sys/class/typec/port0"

/**
 * @brief Write a string to an existing file.
 * @param path Path to the file or attribute.
 * @param value String to write.
 * @note Open and write failures are reported to stderr.
 */
void
write_to_file(const char *path,
              const char *value);

/**
 * @brief Read the first line of a file, removing its trailing newline.
 * @param path Path to the file.
 * @return Newly allocated string (free with free()), or NULL on failure.
 */
char *
read_from_file(const char *path);

/**
 * @brief Check for an active NetworkManager connection named USB Tethering.
 * @return TRUE if the connection is active, otherwise FALSE.
 */
gboolean
is_usb_tethering_active(void);

#endif /* UTILS_H */

/**
 * SPDX-License-Identifier: GPL-3.0
 * Copyright (C) 2026 Bardia Moshiri <bardia@furilabs.com>
 */

#ifndef ISODRIVE_H
#define ISODRIVE_H

#include <gio/gio.h>
#include <stdbool.h>
#include <hybris/properties/properties.h>

/**
 * @brief Check whether USB gadget configfs is available.
 * @return true if configfs or the alternate Android gadget directory is available.
 */
bool
is_configfs_supported(void);

/**
 * @brief Check whether the legacy Android USB gadget interface is available.
 * @return true if the Android USB enable attribute exists as a regular file.
 */
bool
is_android_usb_supported(void);

/**
 * @brief Configure or remove the configfs mass storage function.
 * @param iso_path Path to the backing image, or an empty string to detach it.
 * @param cdrom Expose the image as a CD-ROM.
 * @param readonly Expose the image as read-only.
 */
void
configure_mass_storage_configfs(const char *iso_path,
                                bool cdrom,
                                bool readonly);

/**
 * @brief Check whether the legacy Android USB gadget is enabled.
 * @return true if the enable attribute contains 1.
 */
bool
is_android_usb_enabled(void);

/**
 * @brief Configure mass storage through the legacy Android USB interface.
 * @param iso_path Path to the backing image, or an empty string to restore MTP.
 */
void
configure_mass_storage_android(const char *iso_path);

/**
 * @brief Expose an existing file as a USB mass storage device.
 * @param path Path to the backing image.
 * @param cdrom Expose the image as a CD-ROM.
 * @param readonly Expose the image as read-only.
 * @param force_configfs Require the configfs backend.
 * @param force_usbgadget Require the legacy Android USB backend.
 * @note If both backend flags are set, configfs takes precedence.
 */
void
mount_iso_file(const char *path,
               gboolean cdrom,
               gboolean readonly,
               gboolean force_configfs,
               gboolean force_usbgadget);

/**
 * @brief Detach the current mass storage image.
 */
void
unmount_iso_file(void);

/**
 * @brief Read the current USB mass storage backing file.
 * @return Newly allocated path, or an empty string if no image is mounted. Free with g_free().
 */
gchar *
read_mounted_file(void);

#endif /* ISODRIVE_H */

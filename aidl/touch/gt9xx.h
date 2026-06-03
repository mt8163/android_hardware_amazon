/*
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <string>

namespace aidl::vendor::amazon::touch::mediatek::gt9xx {

// Returns the base sysfs directory for the goodix-ts device that contains
// touch control nodes (e.g. gesture_enable, key_disable, key_swap).
// It dynamically discovers the path by scanning /sys/class/input/event*/device
// and falls back to scanning /sys/bus/i2c/drivers/goodix-ts/*.
std::string findBasePath();

// Convenience: return full path for a given node under the base path,
// or empty string if not found.
std::string findNodePath(const char* nodeName);

}  // namespace aidl::vendor::amazon::touch::mediatek::gt9xx


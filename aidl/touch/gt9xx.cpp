/*
 * SPDX-License-Identifier: Apache-2.0
 */

#include "gt9xx.h"

#include <android-base/file.h>
#include <android-base/strings.h>

#include <dirent.h>
#include <limits.h>
#include <unistd.h>

#include <string>
#include <vector>

using android::base::ReadFileToString;

namespace aidl::vendor::amazon::touch::mediatek::gt9xx {

static std::string ascendToNode(const std::string& start, const char* node) {
    std::string cur = start;
    for (int i = 0; i < 6; ++i) {
        std::string candidate = cur + "/" + node;
        if (access(candidate.c_str(), F_OK) == 0) return cur;
        auto slash = cur.find_last_of('/');
        if (slash == std::string::npos) break;
        cur = cur.substr(0, slash);
    }
    return {};
}

std::string findBasePath() {
    // 1) Prefer resolving via /sys/class/input to handle dynamic event numbering
    std::vector<std::string> inputs;
    DIR* c = opendir("/sys/class/input");
    if (c) {
        if (auto* e = readdir(c)) {
            // readdir used below in a loop
        }
        rewinddir(c);
        struct dirent* e;
        while ((e = readdir(c)) != nullptr) {
            if (android::base::StartsWith(e->d_name, std::string("event"))) {
                inputs.emplace_back(std::string("/sys/class/input/") + e->d_name);
            }
        }
        closedir(c);
    }
    for (const auto& ev : inputs) {
        std::string name;
        (void)ReadFileToString(ev + "/device/name", &name);
        name = android::base::Trim(name);
        if (name == "goodix-ts" || name == "Goodix-TS") {
            char buf[PATH_MAX];
            if (realpath((ev + "/device").c_str(), buf) == nullptr) continue;
            // Try any known node to anchor the base path
            for (const char* node : {"gesture_enable", "key_disable", "key_swap"}) {
                std::string base = ascendToNode(buf, node);
                if (!base.empty()) return base;
            }
        }
    }
    // 2) Fallback to scanning i2c drivers dirs
    for (const char* drv : {"goodix-ts", "Goodix-TS"}) {
        std::string path = std::string("/sys/bus/i2c/drivers/") + drv;
        DIR* d = opendir(path.c_str());
        if (!d) continue;
        struct dirent* de;
        while ((de = readdir(d)) != nullptr) {
            if (de->d_name[0] == '.') continue;
            std::string dev = path + "/" + de->d_name;
            for (const char* node : {"gesture_enable", "key_disable", "key_swap"}) {
                if (access((dev + "/" + node).c_str(), F_OK) == 0) {
                    closedir(d);
                    return dev;
                }
            }
        }
        closedir(d);
    }
    return {};
}

std::string findNodePath(const char* nodeName) {
    auto base = findBasePath();
    if (base.empty()) return {};
    std::string full = base + "/" + nodeName;
    return access(full.c_str(), F_OK) == 0 ? full : std::string();
}

}  // namespace aidl::vendor::amazon::touch::mediatek::gt9xx


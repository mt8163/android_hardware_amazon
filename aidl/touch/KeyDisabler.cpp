/*
 * SPDX-License-Identifier: Apache-2.0
 */

#include "KeyDisabler.h"
#include "gt9xx.h"

#include <android-base/file.h>
#include <android-base/strings.h>
#include <dirent.h>
#include <unistd.h>
#include <string>
#include <vector>

using android::base::ReadFileToString;
using android::base::WriteStringToFile;

namespace aidl::vendor::amazon::touch::mediatek {

static constexpr const char* kNode = "key_disable";

std::string KeyDisabler::findBasePath() const { return gt9xx::findBasePath(); }

bool KeyDisabler::isSupported() const {
    auto base = findBasePath();
    return !base.empty();
}

ndk::ScopedAStatus KeyDisabler::getEnabled(bool* _aidl_return) {
    auto base = findBasePath();
    std::string val;
    if (!base.empty() && ReadFileToString(base + "/" + kNode, &val)) {
        *_aidl_return = android::base::Trim(val) == "1";
    } else {
        *_aidl_return = false;
    }
    return ndk::ScopedAStatus::ok();
}

ndk::ScopedAStatus KeyDisabler::setEnabled(bool enabled) {
    auto base = findBasePath();
    if (!base.empty()) {
        (void)WriteStringToFile(enabled ? "1" : "0", base + "/" + kNode);
    }
    return ndk::ScopedAStatus::ok();
}

}  // namespace aidl::vendor::amazon::touch::mediatek

/*
 * SPDX-License-Identifier: Apache-2.0
 */

#include "TouchscreenGesture.h"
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

static constexpr const char* kNode = "gesture_enable";

std::string TouchscreenGesture::findBasePath() const { return gt9xx::findBasePath(); }

bool TouchscreenGesture::isSupported() const {
    auto base = findBasePath();
    return !base.empty();
}

ndk::ScopedAStatus TouchscreenGesture::getSupportedGestures(std::vector<Gesture>* _aidl_return) {
    // Expose a single gesture toggle controlling doze/double-tap-to-wake
    std::vector<Gesture> gestures;
    gestures.push_back({0, "Double Tap to Wake", 0});
    *_aidl_return = std::move(gestures);
    return ndk::ScopedAStatus::ok();
}

ndk::ScopedAStatus TouchscreenGesture::setGestureEnabled(const Gesture& gesture, bool enabled) {
    auto base = findBasePath();
    if (!base.empty() && gesture.id == 0) {w
        (void)WriteStringToFile(enabled ? "1" : "0", base + "/" + kNode);
    }
    return ndk::ScopedAStatus::ok();
}

}  // namespace aidl::vendor::amazon::touch::mediatek

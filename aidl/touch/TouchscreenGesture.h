/*
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <aidl/vendor/amazon/touch/mediatek/BnTouchscreenGesture.h>
#include <map>

namespace aidl::vendor::amazon::touch::mediatek {

class TouchscreenGesture : public BnTouchscreenGesture {
  public:
    bool isSupported() const;
    ndk::ScopedAStatus getSupportedGestures(std::vector<Gesture>* _aidl_return) override;
    ndk::ScopedAStatus setGestureEnabled(const Gesture& in_gesture, bool in_enabled) override;
  private:
    std::string findBasePath() const;
};

}  // namespace aidl::vendor::amazon::touch::mediatek


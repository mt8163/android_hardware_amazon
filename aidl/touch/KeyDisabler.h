/*
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <aidl/vendor/amazon/touch/mediatek/BnKeyDisabler.h>

namespace aidl::vendor::amazon::touch::mediatek {

class KeyDisabler : public BnKeyDisabler {
  public:
    bool isSupported() const;
    ndk::ScopedAStatus getEnabled(bool* _aidl_return) override;
    ndk::ScopedAStatus setEnabled(bool in_enabled) override;
  private:
    std::string findBasePath() const;
};

}  // namespace aidl::vendor::amazon::touch::mediatek


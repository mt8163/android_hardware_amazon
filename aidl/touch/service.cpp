/*
 * SPDX-License-Identifier: Apache-2.0
 */

#define LOG_TAG "vendor.amazon.touch.mediatek-service.amazon"

#include "KeyDisabler.h"
#include "KeySwapper.h"
#include "TouchscreenGesture.h"

#include <android-base/logging.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>

using aidl::vendor::amazon::touch::mediatek::KeyDisabler;
using aidl::vendor::amazon::touch::mediatek::KeySwapper;
using aidl::vendor::amazon::touch::mediatek::TouchscreenGesture;

int main() {
    ABinderProcess_setThreadPoolMaxThreadCount(0);

    binder_status_t status = STATUS_OK;

    std::shared_ptr<KeyDisabler> kd = ndk::SharedRefBase::make<KeyDisabler>();
    if (kd->isSupported()) {
        const std::string inst = std::string(KeyDisabler::descriptor) + "/default";
        status = AServiceManager_addService(kd->asBinder().get(), inst.c_str());
        CHECK_EQ(status, STATUS_OK) << "Failed to add service " << inst;
    }

    std::shared_ptr<KeySwapper> ks = ndk::SharedRefBase::make<KeySwapper>();
    if (ks->isSupported()) {
        const std::string inst = std::string(KeySwapper::descriptor) + "/default";
        status = AServiceManager_addService(ks->asBinder().get(), inst.c_str());
        CHECK_EQ(status, STATUS_OK) << "Failed to add service " << inst;
    }

    std::shared_ptr<TouchscreenGesture> tg = ndk::SharedRefBase::make<TouchscreenGesture>();
    if (tg->isSupported()) {
        const std::string inst = std::string(TouchscreenGesture::descriptor) + "/default";
        status = AServiceManager_addService(tg->asBinder().get(), inst.c_str());
        CHECK_EQ(status, STATUS_OK) << "Failed to add service " << inst;
    }

    ABinderProcess_joinThreadPool();
    return EXIT_FAILURE;
}


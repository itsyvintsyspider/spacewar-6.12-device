#include "Vibrator.h"

#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <log/log.h>

using aidl::android::hardware::vibrator::IVibrator;
using phone1::vibrator::Vibrator;

int main() {
    ABinderProcess_setThreadPoolMaxThreadCount(0);

    auto vib = ndk::SharedRefBase::make<Vibrator>();
    const std::string name = std::string() + IVibrator::descriptor + "/default";
    binder_status_t status = AServiceManager_addService(vib->asBinder().get(), name.c_str());
    if (status != STATUS_OK) {
        ALOGE("failed to register %s: %d", name.c_str(), status);
        return EXIT_FAILURE;
    }

    ABinderProcess_joinThreadPool();
    return EXIT_FAILURE;  // should not reach
}

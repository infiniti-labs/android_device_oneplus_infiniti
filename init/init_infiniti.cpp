// SPDX-License-Identifier: Apache-2.0
#include <android-base/logging.h>
#include <sys/system_properties.h>
#include <unistd.h>
#include <string>

namespace {
struct Property { const char* name; const char* value; };

// Stock values shared by every region.
constexpr Property kProperties[] = {
    {"ro.build.user", "root"},
    {"ro.build.host", "kvm-slave-build-s-system-15322722"},
    {"ro.build.flavor", "qssi_64-user"},
    {"ro.build.description", "qssi_64-user 17 CP2A.260605.016 1795549395578 release-keys"},
    {"ro.boot.vbmeta.boot.digest", "a8cb90c5a5e17f88b808a981c03d3cb5afe6f339aa75f2a3164538f467bc9839"},
    {"ro.boot.vbmeta.dtbo.digest", "8ce240f7f81a6489ac226638e6ddaccaf5d5b6ed6ecb4c03637c983f50748e4a"},
    {"ro.boot.vbmeta.init_boot.digest", "ef7b15ed5679d9b327f4843f0d689be607937ee48b2a7eaf33472a5b21baff1d"},
    {"ro.boot.vbmeta.public_key_digest", "8d897f62492ea617f777bad41a5711ab621fcac1efc1865b890328ee8c3853bb"},
    {"ro.boot.vbmeta.pvmfw.digest", "e030773125d7d8be2110cdb78295a76e14ea9aad69f693ac1f821e5fc1b6c318"},
    {"ro.boot.vbmeta.vendor_boot.digest", "8e5d88557cce8a97d9d19ad84e8650f7be61cd20c5838023d8377a438e8c5049"},
    {"ro.boot.vbmeta.size", "19776"},
    {"ro.boot.vbmeta.digest", "faa5ce9281de83d7ffdf094cee3884701965b738855917908c31dee067d9ea2e"},
};

// Recovery and fastbootd gate flashing and adb on an orange verified boot state.
constexpr Property kRecoveryProperties[] = {
    {"ro.boot.verifiedbootstate", "orange"},
};

void Override(const Property& property) {
    const auto* existing = __system_property_find(property.name);
    const auto length = std::char_traits<char>::length(property.value);
    const int result = existing
            ? __system_property_update(const_cast<prop_info*>(existing), property.value, length)
            : __system_property_add(property.name, std::char_traits<char>::length(property.name),
                                    property.value, length);
    if (result != 0) LOG(ERROR) << "infiniti: could not override " << property.name;
}
}  // namespace

// Use the standard device init hook to override existing read-only properties.
void vendor_load_properties() {
    for (const auto& property : kProperties) Override(property);
    if (access("/system/bin/recovery", F_OK) == 0) {
        for (const auto& property : kRecoveryProperties) Override(property);
    }
}

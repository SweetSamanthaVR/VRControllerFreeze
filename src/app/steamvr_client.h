#pragma once

#include <openvr.h>

#include <string>
#include <vector>

#include "../common/shared_state.h"
#include "hand_logic.h"

namespace vr_controller_freeze::app {

// Controller-button toggles pressed since the last poll.
struct ToggleRequests {
    bool left = false;
    bool right = false;
    bool both = false;
};

// The app's connection to SteamVR, as a background application: it never starts SteamVR itself.
class SteamVrClient {
public:
    // Returns false if SteamVR is not running or refuses the connection; Status() and FailureName()
    // then say why. Problems that still leave a usable connection are added to warnings. The app's
    // manifest is registered permanently when it should start with SteamVR, otherwise only for this run.
    bool Connect(bool permanentManifest, std::vector<std::wstring>& warnings);
    void Disconnect();
    bool Connected() const { return system_ != nullptr; }
    SteamVrStatus Status() const;
    std::wstring FailureName() const;

    // Whether SteamVR starts this app when SteamVR starts. Needs a connection.
    bool AutoStart() const;
    // Registers the manifest permanently and sets SteamVR's auto-launch flag. Returns an empty string
    // on success, otherwise the reason.
    std::wstring SetAutoStart(bool enabled);

    // Processes SteamVR events. Returns true if SteamVR is quitting; the connection is then closed.
    bool PollQuit();

    // The device holding the hand role, or kInvalidDeviceIndex.
    LONG HandDevice(bool left) const;
    std::wstring DeviceModel(LONG deviceIndex) const;

    ToggleRequests PollToggles();
    // One pulse to confirm a freeze, two to confirm an unfreeze.
    void ConfirmationHaptic(bool left, bool twice);
    bool OpenBindings();

private:
    void ResetActionHandles();
    bool ReadPress(vr::VRActionHandle_t action) const;

    vr::IVRSystem* system_ = nullptr;
    vr::EVRInitError lastInitError_ = vr::VRInitError_Init_NoServerForBackgroundApp;
    vr::VRActionSetHandle_t actionSet_ = vr::k_ulInvalidActionSetHandle;
    vr::VRActionHandle_t toggleLeft_ = vr::k_ulInvalidActionHandle;
    vr::VRActionHandle_t toggleRight_ = vr::k_ulInvalidActionHandle;
    vr::VRActionHandle_t toggleBoth_ = vr::k_ulInvalidActionHandle;
    vr::VRActionHandle_t hapticLeft_ = vr::k_ulInvalidActionHandle;
    vr::VRActionHandle_t hapticRight_ = vr::k_ulInvalidActionHandle;
};

} // namespace vr_controller_freeze::app

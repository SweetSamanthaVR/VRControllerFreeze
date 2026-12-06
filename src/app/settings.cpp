#include "settings.h"

#include <windows.h>

namespace vr_controller_freeze::app {
namespace {

constexpr wchar_t kKey[] = L"Software\\VRControllerFreeze";

bool LoadFlag(const wchar_t* name, bool fallback) {
    DWORD value = fallback ? 1 : 0;
    DWORD size = sizeof(value);
    if (::RegGetValueW(HKEY_CURRENT_USER, kKey, name, RRF_RT_REG_DWORD, nullptr, &value, &size) != ERROR_SUCCESS) {
        return fallback;
    }
    return value != 0;
}

void SaveFlag(const wchar_t* name, bool enabled) {
    const DWORD value = enabled ? 1 : 0;
    ::RegSetKeyValueW(HKEY_CURRENT_USER, kKey, name, REG_DWORD, &value, sizeof(value));
}

} // namespace

bool LoadDarkMode() { return LoadFlag(L"DarkMode", true); }
void SaveDarkMode(bool dark) { SaveFlag(L"DarkMode", dark); }
bool LoadAutoFreeze() { return LoadFlag(L"AutoFreeze", false); }
void SaveAutoFreeze(bool enabled) { SaveFlag(L"AutoFreeze", enabled); }
bool LoadStartWithSteamVr() { return LoadFlag(L"StartWithSteamVR", false); }
void SaveStartWithSteamVr(bool enabled) { SaveFlag(L"StartWithSteamVR", enabled); }

} // namespace vr_controller_freeze::app

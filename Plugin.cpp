// SPDX-License-Identifier: MPL-2.0
#include "UIUtilities.h"

namespace adanos {
extern "C" __declspec(dllexport) void DrawAdanosFocusHpV1(Frame& frame) {
    if (frame.hud.displayedFocus)
        frame.current=utilities::drawFocus(frame.g,*frame.hud.displayedFocus);
}

extern "C" __declspec(dllexport) const PluginV1* GetAdanosPluginV1() {
    static const PluginV1 api{.tab=UtilitiesTab,.draw=[](Frame& frame) {
        const auto& values=frame.hud.vitalValues();
        if (values) frame.current=utilities::draw(frame.g,frame.options,*values);
    }};
    return &api;
}
} // namespace adanos

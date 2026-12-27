// SPDX-License-Identifier: MPL-2.0
#pragma once

#include "Hud.h"

namespace adanos::utilities {

inline std::wstring caption(Vital value,int index,bool named) {
    const wchar_t* labels[]{L"HP",tr(L"Wytrz.",L"Stam."),L"Mana"};
    std::wstring text;
    if (named) text=std::wstring(labels[index])+L"  ";
    return text+std::to_wstring(value.current)+L" / "+std::to_wstring(value.maximum);
}

// Centers of Health, Endurance and Mana from the two G3.gui.res layouts.
// Horizontal bars anchor to bottom center, vertical bars to bottom right.
inline Gdiplus::PointF position(int w,int h,float scale,int index,bool stacked,bool above) {
    if (stacked) {
        // Put labeled rows above the whole stack to avoid covering another bar.
        float bottom=above ? 88.f+(2-index)*16.f : 70.5f-index*20.f;
        return {w-116.5f*scale,h-bottom*scale};
    }
    constexpr float offset[]{-395.5f,.5f,395.5f};
    return {w*.5f+offset[index]*scale,h-(above ? 31.5f : 17.f)*scale};
}

inline RECT number(Gdiplus::Graphics& g,const std::wstring& text,Gdiplus::PointF at,float scale,float size,
                   Gdiplus::FontFamily& family,Gdiplus::Pen& border,Gdiplus::SolidBrush& ink) {
    using namespace Gdiplus;
    GraphicsPath path;
    if (path.AddString(text.c_str(),-1,&family,FontStyleBold,size,PointF(),nullptr)!=Ok) return {};
    RectF box;
    path.GetBounds(&box);
    if (box.Width<=0 || box.Height<=0) return {};
    float fit=std::min(1.f,(180.f*scale)/box.Width);
    Matrix transform(fit,0,0,fit,at.X-(box.X+box.Width/2)*fit,at.Y-(box.Y+box.Height/2)*fit);
    path.Transform(&transform);
    g.DrawPath(&border,&path);
    g.FillPath(&ink,&path);
    path.GetBounds(&box,nullptr,&border);
    RECT bounds{LONG(std::floor(box.X))-2,LONG(std::floor(box.Y))-2,
                LONG(std::ceil(box.GetRight()))+2,LONG(std::ceil(box.GetBottom()))+2};
    return bounds;
}

inline RECT drawFocus(Gdiplus::Graphics& g,Vital value) {
    using namespace Gdiplus;
    Rect view;
    if (!value.valid() || value.current<=0 || g.GetVisibleClipBounds(&view)!=Ok ||
        view.Width<640 || view.Height<360) return {};
    float scale=std::min(view.Width/1024.f,view.Height/768.f);
    // IDC_VIEW_BAR_FOCUS_2, top center, (411,10)-(612,28/29).
    PointF at(view.Width*.5f-.5f*scale,19.25f*scale);
    FontFamily family(L"Georgia");
    SolidBrush ink(Color(255,255,239,205));
    Pen border(Color(245,14,9,16),std::max(2.f,1.65f*scale));
    border.SetLineJoin(LineJoinRound);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    return number(g,caption(value,0,false),at,scale,std::max(10.f,11.f*scale),family,border,ink);
}

inline RECT draw(Gdiplus::Graphics& g,const Options& options,const HeroVitals& values) {
    using namespace Gdiplus;
    Rect view;
    if (!options.showUtilities() || g.GetVisibleClipBounds(&view)!=Ok ||
        view.Width<640 || view.Height<360) return {};
    const float scale=std::min(view.Width/1024.f,view.Height/768.f);
    const bool stacked=options[UiStacked]!=0;
    FontFamily family(L"Georgia");
    SolidBrush ink(Color(255,255,239,205));
    Pen border(Color(245,14,9,16),std::max(2.f,1.65f*scale));
    border.SetLineJoin(LineJoinRound);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    RECT result{};
    for (int i=0;i<3;++i) {
        const auto mode=options[UiHealth+i];
        if (!mode || !values[i].valid()) continue;
        const bool above=mode==2;
        auto at=position(view.Width,view.Height,scale,i,stacked,above);
        auto text=caption(values[i],i,stacked && above);
        // The middle bar sits just below the quickslots in the horizontal HUD.
        float size=std::max(10.f,(above && !stacked ? 10.f : 11.f)*scale);
        auto bounds=number(g,text,at,scale,size,family,border,ink);
        UnionRect(&result,&result,&bounds);
    }
    return result;
}
} // namespace adanos::utilities

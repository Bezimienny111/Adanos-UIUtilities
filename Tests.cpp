// SPDX-License-Identifier: MPL-2.0
#include "UIUtilities.h"
#include <cassert>
#include <cstdio>

using namespace adanos;
using namespace adanos::utilities;

// Exercise the real painter on a schematic background without launching Adanos.
static void preview(Options options) {
    using namespace Gdiplus;
    constexpr int width=1280,height=960;
    const HeroVitals values{{{237,300},{85,150},{89,120}}};
    constexpr ARGB colors[]{0xffa52f25,0xffd2a951,0xff2479a5};
    Bitmap sample(width,128,PixelFormat32bppPARGB);
    {
        Graphics output(&sample);
        for (int row=0;row<2;++row) {
            Bitmap layer(width,height,PixelFormat32bppPARGB);
            {
                Graphics g(&layer);
                g.Clear(Color(0xff242421));
                for (int i=0;i<3;++i) {
                    options.uiValues[UiHealth-UiEnabled+i]=1+row;
                    auto center=position(width,height,1.25f,i,false,false);
                    int x=int(center.X)-125,y=int(center.Y)-11;
                    SolidBrush edge(Color(0xffb7a37e)),base(Color(0xff0f0f0e)),fill{Color(colors[i])};
                    g.FillRectangle(&edge,x,y,250,22);
                    g.FillRectangle(&base,x+1,y+1,248,20);
                    g.FillRectangle(&fill,x+4,y+4,242*values[i].current/values[i].maximum,14);
                }
                draw(g,options,values);
            }
            assert(output.DrawImage(&layer,Rect(0,row*64,width,64),0,height-64,width,64,UnitPixel)==Ok);
        }
    }
    const CLSID png={0x557cf406,0x1a04,0x11d3,{0x9a,0x73,0,0,0xf8,0x1e,0xf3,0x2e}};
    assert(sample.Save(L"UIUtilities.png",&png)==Ok);
}

static void checkLabels() {
    Options opts(L"");
    opts.loadUtilities(std::filesystem::absolute(L"../UIUtilities.ini").c_str());
    preview(opts);
    const HeroVitals values{{{237,300},{0,150},{89,120}}};
    assert(caption(values[0],0,false)==L"237 / 300");
    englishUI=true;
    assert(caption(values[1],1,true)==L"Stam.  0 / 150");
    englishUI=false;
    assert(caption(values[1],1,true)==L"Wytrz.  0 / 150");
    assert(caption(values[2],2,true)==L"Mana  89 / 120");
    assert(!Vital{}.valid());
    auto hp=position(2560,1440,1.875f,0,false,false);
    assert(std::abs(hp.X-538.4f)<1 && std::abs(hp.Y-1408.f)<1);
    auto mana=position(2560,1440,1.875f,2,true,false);
    assert(std::abs(mana.X-2342.f)<1 && std::abs(mana.Y-1383.f)<1);
    for (auto [w,h]:{std::pair{1280,720},{1440,900},{1920,1080},{2560,1440},{3440,1440}}) {
        Gdiplus::Bitmap target(w,h,PixelFormat32bppPARGB);
        Gdiplus::Graphics g(&target);
        auto focus=drawFocus(g,{993,1000});
        const float scale=std::min(w/1024.f,h/768.f);
        assert(!IsRectEmpty(&focus) && std::abs((focus.left+focus.right)*.5f-w*.5f)<2);
        assert(std::abs((focus.top+focus.bottom)*.5f-19.25f*scale)<2);
        assert(focus.top>=0 && focus.right<w && focus.left>0);
        auto dead=drawFocus(g,{0,1000}),invalid=drawFocus(g,{42,0});
        assert(IsRectEmpty(&dead) && IsRectEmpty(&invalid));
        for (unsigned stacked:{0u,1u}) {
            opts.uiValues[UiStacked-UiEnabled]=stacked;
            for (int code=0;code<27;++code) {
                int n=code;
                for (int i=0;i<3;++i) {
                    opts.uiValues[UiHealth-UiEnabled+i]=n%3;
                    n/=3;
                }
                auto area=draw(g,opts,values);
                assert(bool(IsRectEmpty(&area))==(code==0));
                assert(area.left>=0 && area.right<=w && area.top>=0 && area.bottom<=h);
            }
        }
        auto none=draw(g,opts,{});
        assert(IsRectEmpty(&none));
    }
}

int main() {
    ULONG_PTR token{};
    Gdiplus::GdiplusStartupInput input;
    assert(Gdiplus::GdiplusStartup(&token,&input,nullptr)==Gdiplus::Ok);
    checkLabels();
    Gdiplus::GdiplusShutdown(token);
    puts("UIUtilities: NPC HP, captions, 27 mode combinations, two HUD layouts and five resolutions OK");
}

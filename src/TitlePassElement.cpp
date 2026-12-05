#include "TitlePassElement.hpp"
#include <hyprland/src/render/Context.hpp>
#include <hyprland/src/output/Monitor.hpp>
#include "TitleDeco.hpp"

CTitlePassElement::CTitlePassElement(const CTitlePassElement::STitleData& data_) : data(data_) {
    ;
}

std::vector<UP<IPassElement>> CTitlePassElement::draw(Render::CRenderContext& ctx) {
    if (const auto DECO = data.deco.lock())
        DECO->renderPass(ctx, ctx.m_data.pMonitor.lock(), data.a, data.presentation);
    return {};
}

bool CTitlePassElement::needsLiveBlur(Render::CRenderContext&) {
    return false;
}

bool CTitlePassElement::needsPrecomputeBlur(Render::CRenderContext&) {
    return false;
}

std::optional<CBox> CTitlePassElement::boundingBox(Render::CRenderContext& ctx) {
    const auto DECO     = data.deco.lock();
    const auto PWINDOW  = DECO ? DECO->getOwner() : nullptr;
    const auto PMONITOR = ctx.m_data.pMonitor.lock();
    if (!PWINDOW || !PMONITOR)
        return std::nullopt;

    // no texture yet means no size yet; returning nothing keeps the element from being
    // culled before its first draw, which is where the texture gets made
    auto box = DECO->pillBoxGlobal(PWINDOW, data.presentation);
    if (box.w <= 0 || box.h <= 0)
        return std::nullopt;

    return box.translate(-PMONITOR->m_position).expand(2 + glowReach());
}

#pragma once
#include <hyprland/src/render/pass/PassElement.hpp>
#include <hyprland/src/render/WindowRenderPresentation.hpp>

class CTitleDeco;

class CTitlePassElement : public IPassElement {
  public:
    struct STitleData {
        WP<CTitleDeco>                    deco;
        float                             a = 1.F;
        Render::SWindowRenderPresentation presentation;
    };

    CTitlePassElement(const STitleData& data_);
    virtual ~CTitlePassElement() = default;

    virtual std::vector<UP<IPassElement>> draw(Render::CRenderContext& ctx) override;
    virtual bool                          needsLiveBlur(Render::CRenderContext& ctx) override;
    virtual bool                          needsPrecomputeBlur(Render::CRenderContext& ctx) override;
    virtual std::optional<CBox>           boundingBox(Render::CRenderContext& ctx) override;

    virtual const char*                   passName() override {
        return "CTitlePassElement";
    }

    virtual ePassElementType type() override {
        return EK_CUSTOM;
    }

  private:
    STitleData data;
};

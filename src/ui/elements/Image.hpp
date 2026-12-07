#pragma once

#include <SDL3/SDL.h>
#include "ui/elements/UIBase.hpp"

class Image : public UI::Element
{
public:
    explicit Image(std::size_t index)
    : UI::Element(index)
    {
    }

    [[nodiscard]] auto load([[maybe_unused]] SDL_Renderer* renderer) -> bool
    {
        return true;
    }

    auto render([[maybe_unused]] SDL_Renderer* renderer) const -> void
    {

    }

    [[nodiscard]] auto getCollider() const -> SDL_FRect { return m_bounds; }

    auto onHover(bool) -> void {}
    auto onPress(bool) -> void {}
    auto onRelease(bool) -> void {}

private:
    SDL_FRect m_bounds {};
};

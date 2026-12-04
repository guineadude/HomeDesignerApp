#pragma once
#include <SDL3/SDL.h>

namespace UI
{
    enum class Anchor {
        TopLeft,    TopCenter,    TopRight,
        CenterLeft, Center,       CenterRight,
        BottomLeft, BottomCenter, BottomRight,
    };
    struct Style {
        bool visible {true};
        SDL_FPoint padding {};
        SDL_FPoint margin {};
    };
    struct Layout {    
        Anchor anchor {Anchor::TopLeft};
        SDL_FPoint offset {};
    };

    class Element
    {
        public:
        //getters
        auto getStyle() const -> const Style& { return m_style; }
        auto getLayout() const -> const Layout& { return m_layout; }
        auto getScale() const -> float { return m_scale; }
        auto getSize() const -> const SDL_FPoint& { return m_size; }
        auto getCurrentBounds() const -> const SDL_FRect& { return m_currentBounds; }
        //setters
        void setStyle(const Style& style) { m_style = style; }
        void setLayout(const Layout& layout) { m_layout = layout; }
        void setScale(float scale) { m_scale = scale; }
        void setSize(const SDL_FPoint& size) { m_size = size; }
        void setCurrentBounds(const SDL_FRect& bounds) { m_currentBounds = bounds; }

        [[maybe_unused]] auto onHover() -> void {}
        [[maybe_unused]] auto onClick() -> void {}
        [[maybe_unused]] auto onRelease() -> void {}

        protected:
        Style m_style {};
        Layout m_layout {};
        float m_scale {1.0f};
        SDL_FPoint m_size {};          
        SDL_FRect m_currentBounds {};  
    };
}
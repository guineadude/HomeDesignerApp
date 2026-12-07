#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include <optional>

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
        SDL_FPoint pivot {};
    };
    struct Hierarchy {
        std::optional<std::size_t> parent {std::nullopt};
        std::vector<std::size_t> children {};
    };

    class Element
    {
        public:
        explicit Element(std::size_t index) : m_index(index) {}
        //layout and style getters
        [[nodiscard]] auto getStyle() const -> const Style& { return m_style; }
        [[nodiscard]] auto getLayout() const -> const Layout& { return m_layout; }
        [[nodiscard]] auto getSize() const -> const SDL_FPoint& { return m_size; }
        [[nodiscard]] auto getCurrentBounds() const -> const SDL_FRect& { return m_currentBounds; }
        [[nodiscard]] auto hasParent() const -> bool { return m_hierarchy.parent.has_value(); }
        //hierarchy getters
        [[nodiscard]] auto getHierarchy() const -> const Hierarchy& { return m_hierarchy; }
        [[nodiscard]] auto getIndex() const -> std::size_t { return m_index; }
        //layout and style setters
        auto setSize(const SDL_FPoint& size) -> void { m_size = size; }
        auto setCurrentBounds(const SDL_FRect& bounds) -> void { m_currentBounds = bounds; }
        auto setStyle(const Style& style) -> void { m_style = style; }
        auto setLayout(const Layout& layout) -> void { m_layout = layout; }
        //hierarchy setters
        auto setParent(std::optional<std::size_t> parent) -> void { m_hierarchy.parent = parent; }
        auto setIndex(std::size_t index) -> void { m_index = index; }
        //hierarchy modifiers
        auto addChild(UI::Element& child) -> void {
            m_hierarchy.children.push_back(child.getIndex());
            child.setParent(m_index);
        }
        //layout modifiers
        auto increaseSizeByScale(const SDL_FPoint& size) -> void {
             m_currentBounds.w = (m_size.x += size.x);
             m_currentBounds.h = (m_size.y += size.y);
        }

        protected:
        Style m_style {};
        Layout m_layout {};
        SDL_FPoint m_size {1.0f};      
        std::size_t m_index {};
        SDL_FRect m_currentBounds {};  
        Hierarchy m_hierarchy {};
    };
}
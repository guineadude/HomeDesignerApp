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
        //getters
        [[nodiscard]] auto getStyle() const -> const Style& { return m_style; }
        [[nodiscard]] auto getLayout() const -> const Layout& { return m_layout; }
        [[nodiscard]] auto getSize() const -> const SDL_FPoint& { return m_size; }
        [[nodiscard]] auto getCurrentBounds() const -> const SDL_FRect& { return m_currentBounds; }
        [[nodiscard]] auto getParent() const -> std::optional<std::size_t> { return m_hierarchy.parent; }
        [[nodiscard]] auto getChildren() const -> const std::vector<std::size_t>& { return m_hierarchy.children; }
        //setters
        auto setSize(const SDL_FPoint& size) -> void { m_size = size; }
        auto setCurrentBounds(const SDL_FRect& bounds) -> void { m_currentBounds = bounds; }
        auto setStyle(const Style& style) -> void { m_style = style; }
        auto setLayout(const Layout& layout) -> void { m_layout = layout; }
        auto setParent(std::optional<std::size_t> parent) -> void { m_hierarchy.parent = parent; }
        [[nodiscard]] auto getParentIndex() const -> std::optional<std::size_t> { return m_hierarchy.parent; }

        //TODO bug: setParent(index) gives the child its OWN index as parent - it needs this element's index,
        //     which an element doesn't know. Move linking into one UIGroup::attach(parentIndex, childIndex)
        //     that sets both sides, so the links can't get out of sync
        auto addChild(UI::Element* child, std::size_t index) -> void {
            if(child) {
                m_hierarchy.children.push_back(index);
                child->setParent(index);
            }
        }     
        auto increaseSizeByScale(const SDL_FPoint& size) -> void {
             m_currentBounds.w = (m_size.x += size.x);
             m_currentBounds.h = (m_size.y += size.y);
        }

        protected:
        Style m_style {};
        Layout m_layout {};
        SDL_FPoint m_size {1.0f};          
        SDL_FRect m_currentBounds {};  
        Hierarchy m_hierarchy {};
    };
}
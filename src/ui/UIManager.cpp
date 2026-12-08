#include "ui/UIManager.hpp"
#include "core/HitTest.hpp"
#include "core/Collision.hpp"
#include "ui/elements/UIBase.hpp"

#include <algorithm>
#include <ranges>
#include <utility>
#include <vector>

namespace
{
    // get the underlying UI::Element from a UIElement variant
    auto asElement(const UIElement& el) -> const UI::Element&
    {
        return std::visit([](const auto& e) -> const UI::Element& { return e; }, el);
    }

    auto renderElement(const UIElement& el, SDL_Renderer* renderer) -> void
    {
        std::visit([&](const auto& element) { element.render(renderer); }, el);
    }

    template <typename Group, typename Fn>
    auto walkVisibleSubtree(Group& group, std::size_t index, Fn&& visit) -> void
    {
        auto& el { group.elements[index] };
        const auto& base { asElement(group.elements[index]) };
        // if the element is not visible, we skip it and its entire subtree
        if (!base.getStyle().visible) return;

        // visit the current element before its children to maintain pre-order traversal
        visit(el);

        // walk all visible children of this element recursively
        for (const auto child : base.getHierarchy().children)
            walkVisibleSubtree(group, child, visit);
    }

    template <typename Group, typename Fn>
    auto walkVisibleTrees(Group& group, Fn&& visit) -> void
    {
        //find root elements in the group and walk their visible subtrees
        for (std::size_t i {}; i < group.elements.size(); ++i)
            if (!asElement(group.elements[i]).hasParent()) 
                walkVisibleSubtree(group, i, visit); 

    }

    template <typename Groups>
    auto findTopmostHit(Groups& groups, const SDL_FPoint& mousePos) -> const UIElement*
    {
        // iterate over groups in reverse order to respect z-order (topmost groups first)
        for (auto& [key, group] : groups | std::views::reverse)
        {
            if (!group.visible) continue;

            std::vector<const UIElement*> drawn {};
            // collect all visible elements in draw order for this group, ordered from back to front (first drawn = bottommost in zorder)
            walkVisibleTrees(group, [&drawn](const UIElement& el) { drawn.push_back(&el); });

            // find the topmost hit element by checking in reverse draw order (last drawn = topmost in zorder)
            for (const auto* el : drawn | std::views::reverse)
            {
                const bool hit { std::visit([&](const auto& element)
                    { return Collision::checkMouseHit(mousePos, element.getCollider()); }, *el) };
                if (hit) return el;
            }
        }
        return nullptr;
    }

    template <typename Groups, typename Fn>
    auto handleTopMostCollision(Groups& groups, const UIElement* topmost, bool flag, Fn&& visit) -> void
    {        
        //for each group
        for (auto& [key, group] : groups)
        {
            if(!group.visible) continue;

            for (auto& el : group.elements)
            {
                // flag whether this element was hit by the mouse; only the topmost element under the mouse will have hit == true, all others will be false
                const bool hit { &el == topmost };

                std::visit([&](auto& element)
                {
                    visit(element, hit);
                }, el);
            }
        }
    }
}

auto UIManager::renderGroups(SDL_Renderer* renderer) const -> void
{
    for (const auto& [name, group] : m_groups)
    {
        if(!group.visible) continue;
        walkVisibleTrees(group, [renderer](const UIElement& el) { renderElement(el, renderer); });
    }
}

auto UIManager::handleMouseButton(const SDL_MouseButtonEvent& e) -> void
{
    const SDL_FPoint mousePos{e.x, e.y};
    const bool isDown{e.type == SDL_EVENT_MOUSE_BUTTON_DOWN};

    // only the topmost element under the mouse counts as hit
    const UIElement* const topmost { findTopmostHit(m_groups, mousePos) };
    handleTopMostCollision(m_groups, topmost, isDown,
        [isDown](auto& element, bool hit) { if(isDown) element.onPress(hit); else element.onRelease(hit); });
}

    
auto UIManager::handleHover(const SDL_MouseMotionEvent& e) -> void
{
    const SDL_FPoint mousePos{e.x, e.y};
    const bool isOver{e.type == SDL_EVENT_MOUSE_MOTION};

    // only the topmost element under the mouse counts as hit
    const UIElement* const topmost { findTopmostHit(m_groups, mousePos) };

    handleTopMostCollision(m_groups, topmost, isOver,
        [](auto& element, bool hit) { element.onHover(hit); });
}

auto UIManager::toggleGroup(const std::string& name) -> void
{
    if(auto* w = getGroup(name))
        w->visible = !w->visible;
}

auto UIManager::getGroup(const std::string& name) const -> const UIGroup*
{
    const auto it { std::ranges::find_if(m_groups,
        [&name](const auto& entry) { return entry.first.second == name; }) };
    return it != m_groups.end() ? &it->second : nullptr;
}
auto UIManager::getGroup(const std::string& name) -> UIGroup*
{
    const auto it { std::ranges::find_if(m_groups,
        [&name](const auto& entry) { return entry.first.second == name; }) };
    return it != m_groups.end() ? &it->second : nullptr;
}
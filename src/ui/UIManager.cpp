#include "ui/UIManager.hpp"
#include "core/HitTest.hpp"
#include "core/Collision.hpp"
#include "ui/elements/UIBase.hpp"

#include <algorithm>
#include <ranges>

namespace
{
    auto asElement(const UIElement& el) -> const UI::Element&
    {
        return std::visit([](const auto& e) -> const UI::Element& { return e; }, el);
    }

    auto renderElement(const UIElement& el, SDL_Renderer* renderer) -> void
    {
        std::visit([&](const auto& element) { element.render(renderer); }, el);
    }
}

//TODO pass a RenderContext { clip, visible } down the tree (by const&):
//     - return early if !ctx.visible or style hidden (skips the whole subtree)
//     - SDL_SetRenderClipRect to ctx.clip, then render this element
//     - child ctx: clip = intersect(ctx.clip, bounds), visible = ctx.visible && style.visible
//     - roots start with the full window rect; reset the clip (nullptr) after the pass
//     element render() functions take the RenderContext, not the Hierarchy
auto UIManager::renderTree(const UIGroup& group, std::size_t index, SDL_Renderer* renderer) const -> void
{
    const auto& el { group.elements[index] };
    renderElement(el, renderer); // parent first, so children draw on top

    for (const auto child : asElement(el).getChildren())
        renderTree(group, child, renderer);
}

auto UIManager::renderGroups(SDL_Renderer* renderer) const -> void
{
    for (const auto& [name, group] : m_groups)
    {
        if(!group.visible) continue;
        for (std::size_t i {}; i < group.elements.size(); ++i)
        {
            if(!asElement(group.elements[i]).getParent()) // roots only; renderTree draws the rest
                renderTree(group, i, renderer);
        }
    }
}

auto UIManager::handleMouseButton(const SDL_MouseButtonEvent& e) -> void
{
    const SDL_FPoint mousePos{e.x, e.y};
    const bool isDown{e.type == SDL_EVENT_MOUSE_BUTTON_DOWN};

    // highest z first
    for (auto& [key, group] : m_groups | std::views::reverse)
    {
        if(!group.visible) continue;

        for (auto& el : group.elements)
        {
            std::visit([&](auto& element)
            {
                const bool hit{Collision::checkMouseHit(mousePos, element.getCollider())};
                if(isDown)
                    element.onPress(hit);
                else
                    element.onRelease(hit);
            }, el);
    
        }
    }    
}


auto UIManager::handleHover(const SDL_MouseMotionEvent& e) -> void
{
    if(e.type != SDL_EVENT_MOUSE_MOTION) return;
    const auto mousePos { HitTest::handleMouseMotion(e) };
    const auto updateHover = [&mousePos](auto& el)
    {
        std::visit([&](auto& element)
        {
            element.onHover(Collision::checkMouseHit(mousePos, element.getCollider()));
        }, el);
    };

    // highest z first
    for (auto& [key, group] : m_groups | std::views::reverse)
    {
        if(!group.visible) continue;
        
        for (auto& el : group.elements)
        {
            updateHover(el);
        }
    }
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
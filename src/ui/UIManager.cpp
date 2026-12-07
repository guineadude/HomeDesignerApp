#include "ui/UIManager.hpp"
#include "core/HitTest.hpp"
#include "core/Collision.hpp"

#include <algorithm>
#include <ranges>

auto UIManager::renderGroups(SDL_Renderer* renderer) const -> void
{
    const auto renderElement = [&](const auto& el)
    {
        std::visit([&](const auto& element)
        {
            element.render(renderer);
        }, el);
    };

    for (const auto& [name, group] : m_groups)
    {
        if(!group.visible) continue;
        for (const auto& el : group.elements)
        {
            renderElement(el);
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
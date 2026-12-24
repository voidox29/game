#ifndef GAME_MENU_H_
#define GAME_MENU_H_

#include <SFML/Graphics.hpp>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace game_menu
{
    enum class Align
    {
        Left,
        Center,
        Right
    };

    struct ColorScheme
    {
        std::uint32_t titleColor = 0xffffff;
        std::uint32_t itemColor = 0xffffff;
        std::uint32_t selectedColor = 0xff22f1;
    };

    struct Padding
    {
        float top = 0.f;
        float left = 0.f;
    };

    struct Style
    {
        const sf::Font *TitleFont = nullptr;
        const sf::Font *ItemFont = nullptr;
        unsigned int TitleFontSize = 36;
        unsigned int ItemFontSize = 24;
        float MenuTitleScaleFactor = 1.f;
        float MenuItemScaleFactor = 1.f;
        ColorScheme colorScheme{};
        Padding PaddingTitle{};
        Padding PaddingItems{};
        Align TitleAlign = Align::Center;
        Align ItemAlign = Align::Center;
    };

    struct MenuItem
    {
        std::string title;
        std::function<void(sf::RenderTarget &)> action;
    };

    struct MenuConfig
    {
        std::string title;
        std::vector<MenuItem> items;
        Style style{};
    };

    struct Menu
    {
        sf::RenderWindow &window;
        MenuConfig config;
        std::size_t selected = 0;
    };

    inline sf::Color color_from_hex(std::uint32_t hex)
    {
        return sf::Color(
            static_cast<std::uint8_t>((hex >> 16) & 0xFF),
            static_cast<std::uint8_t>((hex >> 8) & 0xFF),
            static_cast<std::uint8_t>(hex & 0xFF),
            255);
    }

    inline float aligned_x(const sf::Text &text, float window_width, Align align, float left_pad)
    {
        sf::FloatRect bounds = text.getGlobalBounds();
        if (align == Align::Center)
            return (window_width - bounds.size.x) / 2.f + left_pad;
        if (align == Align::Right)
            return window_width - bounds.size.x - left_pad;
        return left_pad;
    }

    inline Menu *create_menu_context(sf::RenderWindow &window, const MenuConfig &config)
    {
        return new Menu{window, config, 0};
    }

    inline void menu_destroy_context(Menu *menu)
    {
        delete menu;
    }

    inline void menu_handle_event(Menu *menu, const sf::Event &event)
    {
        if (!menu || menu->config.items.empty())
            return;

        const auto *key_event = event.getIf<sf::Event::KeyPressed>();
        if (!key_event)
            return;

        const std::size_t count = menu->config.items.size();
        if (key_event->code == sf::Keyboard::Key::Up || key_event->code == sf::Keyboard::Key::W)
        {
            menu->selected = (menu->selected + count - 1) % count;
        }
        else if (key_event->code == sf::Keyboard::Key::Down || key_event->code == sf::Keyboard::Key::S)
        {
            menu->selected = (menu->selected + 1) % count;
        }
        else if (key_event->code == sf::Keyboard::Key::Enter || key_event->code == sf::Keyboard::Key::Space)
        {
            auto &action = menu->config.items[menu->selected].action;
            if (action)
                action(menu->window);
        }
    }

    inline void menu_render(Menu *menu)
    {
        if (!menu)
            return;

        const auto &style = menu->config.style;
        const float win_w = static_cast<float>(menu->window.getSize().x);
        float y = style.PaddingTitle.top;

        if (style.TitleFont)
        {
            sf::Text title(*style.TitleFont, menu->config.title, style.TitleFontSize);
            title.setScale({style.MenuTitleScaleFactor, style.MenuTitleScaleFactor});
            title.setFillColor(color_from_hex(style.colorScheme.titleColor));
            title.setPosition({aligned_x(title, win_w, style.TitleAlign, style.PaddingTitle.left), y});
            menu->window.draw(title);
            y += title.getGlobalBounds().size.y;
        }

        y += style.PaddingItems.top;

        if (style.ItemFont)
        {
            for (std::size_t i = 0; i < menu->config.items.size(); ++i)
            {
                const bool is_selected = (i == menu->selected);
                sf::Text item(*style.ItemFont, menu->config.items[i].title, style.ItemFontSize);
                item.setScale({style.MenuItemScaleFactor, style.MenuItemScaleFactor});
                item.setFillColor(color_from_hex(
                    is_selected ? style.colorScheme.selectedColor : style.colorScheme.itemColor));
                item.setPosition({aligned_x(item, win_w, style.ItemAlign, style.PaddingItems.left), y});
                menu->window.draw(item);
                y += item.getGlobalBounds().size.y + 16.f;
            }
        }
    }
}

using game_menu::create_menu_context;
using game_menu::menu_destroy_context;
using game_menu::menu_handle_event;
using game_menu::menu_render;

#endif

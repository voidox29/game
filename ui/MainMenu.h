#ifndef SS_UI_MAIN_MENU_H_
#define SS_UI_MAIN_MENU_H_

#include <SFML/Graphics.hpp>
#include <functional>

#include <memory>
#include "game_menu/game_menu.h"
namespace game
{
	class MainMenu
	{
		public:
			MainMenu(sf::RenderWindow &w);
			void start();

		private:
			void setup_menu_context();

			sf::RenderWindow &_window;
			sf::Font _font;
			game_menu::Menu *_current_menu;
			std::unique_ptr<game_menu::Menu, std::function<void(game_menu::Menu *)>>
				_main_menu_context;
			bool _is_exit_requested = false;
	};
}

#endif

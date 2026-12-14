#include "MainMenu.h"

#include "core/game.h"

namespace game
{
	MainMenu::MainMenu(sf::RenderWindow &w)
		: _window(w), _main_menu_context(nullptr, menu_destroy_context) //_main_menu_context is a smart pointer.
	           //_main_menu_context(..) starts a smart pointer holding nothing so far.
                  //the smart ptr cleans up the menu with menu_destroy_context when it's no longer needed. 
                  //window(w) stores the window. 
		  //_main_menu_context(..) starts a smart pointer holding nothing so far.
	
	
	{
			setup_menu_context(); //calls it to build the actual menu
		}
	void MainMenu::start() {
		_window.setFrameLimit(60); //60 frames per second
		while (_window.isOpen()) { //game loop
			if(_is_exit_requested) {
				_window.close();
				break;
			}
			sf::Event event;
			while (_window.pollEvent(event)) {
				if(event.type == sf::Event::Closed) {
					_is_exit_requested = true;
					break;
				}
				menu_handle_event(_current_menu, event);
			}
			_window.clear();
			menu_render(_current_menu);
			_window.display();
		}
		}
	void MainMenu::setup_menu_context() {
		_font.loadFromFile("sansation.ttf");//loads the font from working directory into _font
		game_menu::Style style{.TitleFont = &_font,
			.ItemFont= &_font,
			.TitleFontSize = 36,
			.ItemFontSize = 24,
			.MenuTitleScaleFactor = 1,
			.MenuItemScaleFactor = 1.5,
			.colorScheme = {.titleColor = 0xffe7e9,
				.itemColor = 0xffe7e9,
				.selectedColor = 0xFF22F1},
			.PaddingTitle = 
			{
				.top = 100,
				.left = 0,
			},
			.PaddingItems = 
			{
				.top = 40,
			},
			.TitleAlign = game_menu::Align::Center, 
			.ItemAlign = game_menu::Align::Center},

			std::vector<game_menu::MenuItem> items{
				{"New Game", 
					[&] (sf::RenderTarget &target) {
						game::GameController gameController(_&window);
						gameController.start();
					}},
				{"Let's see how well you did", [](sf::RenderTarget &target) {}},
				{"Settings", [](sf::RenderTarget &target) {}},
				{"Exit",
					[&](sf::RenderTarget &target) { this->_is_exit_requested = true; }}};

		game_menu::MenuConfig config{
			.title = "Snake", .items=items, .style = style};
		_main_menu_context.reset(
				create_menu_context(_window, config));
		_current_menu = _main_menu_context.get();
	}
}


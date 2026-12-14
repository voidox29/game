#include "MainMenu.h"

#include "core/game.h"

namespace game
{
	MainMenu::MainMenu(sf::RenderWindow &w)
		: _window(w), _main_menu_context(nullptr, menu_destroy_context) //_main_menu_context is a smart pointer.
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
		_font.loadFromFile("sansation.ttf");
		game_menu::Style style{.TitleFont = 


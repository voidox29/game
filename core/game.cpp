#include "game.h"

#include <memory>
#include <random>

namespace game {

	GameController::GameController(sf::RenderWindow *w) : snake(w) {
		screen =w;
		score = 0;
	}

	void GameController::start(){
		loadResources();
		gameLoop();
	}

	void GameController::gameLoop() {
		bool loopInvariant = true;
		sf::Vector2<int> direction(-1, 0);
		sf::Vector2<int> nextDirection = direction;
		scale = 5;
		/*hard to undersstand this one */
		std::make_unique_ptr<Food> food = 
			std::make_unique<Food>(screen, snake.getNextFoodLocation());
	
	screen->setFrameRateLimit(60);
	
	
	
		while(loopInvariant) {
			setupScene();
			food->drawFood();
			sf::Event event;
			while(screen->pollEvent(event)) {
				if(event.type == sf::Event::KeyReleased) {
					if(event.key.code == sf::Keyboard::Up) {
						direction.y = -1;
						direction.x = 0;
					} else if(event.key.code == sf::Keyboard::Down) {
						direction.y = 1;
						direction.x = 0;
					} else if (event.key.code == sf::Keyboard::Left) {
						direction.x = -1;
						direction.y = 0;
					} else if (event.key.code == sf::Keyboard::right) {
						direction.x = 1;
						direction.y = 0;
					}
				}
				if(event.type == sf::Event::Closed) {
					loopInvariant=false;
					screen->close();
				}

			}
			snake.moveSnake(direction);
			if(snake.died()) {
				loopInvariant = false;
			}
			if(snake.ateFood(food.get())) {
				score++;
				food.reset(new Food(screen, snake.getNextFoodLocation()));
			}
			screen->display();
			
		}
	}

	void GameController::setupScene() {
		screen->clear();
		snake.drawSnake();
	}

	bool checkCollision(const sf::RectangleShape &a, const sf::RectangleShape &b) {
		return a.getGlobalBounds().intersects(b.getGlobalBounds());
	}
	 
	sf::RectangleShape getRectangleAt(sf::Vector2f location, sf::Color color) {
		sf::RectangleShape box;
		box.setSize(sf::Vector2f(BOX_SIZE, BOX_SIZE));
		box.setPosition(location);
		box.setFillColor(color);
		return box;
	}
	void GameControlker::loadResources() {
		//todo
	}
	sf::Font *GameController::getFont(Fonts font) { return &fontList[font]; }

}



#include "snake.h"
#include "game.h"


game::Snake::Snake(sf::RenderWindow *w) { //namespace game -> class snake initialize a new snake // game.Snake->Snake(sf::RenderWindow *w)
	colorBody = sf::Color::Yellow;
	colorHead = sf::Color::Magenta;
	movementScale = 5; //speed of snake per pizels
	screen= w;

	snake_length = 2;
	int x =
		rand.getRandomInt(screen->getSize().x / 4, screen->getSize().x * 3 / 4);
	int y =
		rand.getRandomInt(screen->getSize().y / 4, screen->getSize().y * 3 / 4);
	{
		/* body.push_back(getRectangleAt(sf::Vector2f(x, y), colorHead));
		snake_direction_list.push_front(sf::Vector2<int>(-1, 0)); */
		body.push_back(getRectangleAt(sf::Vector2f(x, y), colorHead));
		snake_direction_list.push_front(sf::Vector2<int>(-1, 0));
		body.push_back(getRectangleAt(sf::Vector2f(x + movementScale, y), colorBody));
		snake_direction_list.push_back(sf::Vector2<int>(-1, 0));
	}
	updateLength = false;
}

void game::Snake::drawSnake() {
	for(int i = 1; i< snake_length; i++) {
		screen->draw(body[i]);
	}
	screen->draw(body[0]);
}

bool game::Snake::died() {
	/* for(int i=BOX_SIZE / (movementScale); i < snake_length; ++i) */
		for(int i=2 * BOX_SIZE / (movementScale); i < snake_length; ++i) {
		{
		if(checkCollision(body[0], body[i]))
			return true;
	}

	int x = body[0].getGlobalBounds().position.x, y = body[0].getGlobalBounds().position.y;
	int mx = screen->getSize().x, my = screen->getSize().y;
	return (x>mx || x<0) || (y>my||y<0);
}
}

bool game::Snake::ateFood(Food *fd) {
	if(updateLength) {
		snake_length++;
		updateLength = false;
	}
	if(checkCollision(body[0], fd->getFood())) {
		updateLength = true;
		sf::Vector2f new_location = body[snake_length - 1].getPosition();
		body.push_back(getRectangleAt(new_location, colorBody));
		snake_direction_list.push_back(lastDirection);
		return true;
	}
	return false;
}

void game::Snake::moveSnake(sf::Vector2<int> direction) {
	snake_direction_list.push_front(direction);
	lastDirection = snake_direction_list.back();
	snake_direction_list.pop_back();
	std::list<sf::Vector2<int>>::iterator i = snake_direction_list.begin();
	int index = 0;
	while(i!=snake_direction_list.end() && index < snake_length) {
		body[index].move({movementScale * (*i).x, movementScale * (*i).y});
		index++;
		i++;
	}
}


sf::Vector2f game::Snake::getNextFoodLocation() {
	bool okay = true;
	while(okay) {
		int x = rand.getRandomInt(0, screen->getSize().x - 4 * BOX_SIZE);
		int y = rand.getRandomInt(0, screen->getSize().y - 4 * BOX_SIZE);
		sf::Vector2f food_loc(x, y);
		okay = true;
		for(int i = 0; i < snake_length; i++) {
			if(body[i].getGlobalBounds().contains(food_loc)) {
				okay = false;
				break;
			}
		}
		if(okay)
			return food_loc;
	}
}



		

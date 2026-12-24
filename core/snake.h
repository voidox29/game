#ifndef SS_HEADER_SNAKE_H_
#define SS_HEADER_SNAKE_H_

#include <SFML/Graphics.hpp>
#include <list>
#include <random>

#include "food.h"

#define SNAKE_MAX_LENGTH 2000

namespace game {

	class Random
	{
		/* a utility class that will generate random numbers */
		std::random_device rd;
		std::mt19937 gen;

		public:
		Random() : gen(rd()) {}

		int getRandomInt(int low, int up)
		{
			std::uniform_int_distribution<> distrib(low, up);
			return distrib(gen);
		
	
		}
	};
	class Snake {
	
		public:
			Snake(sf::RenderWindow *w);
			void drawSnake();
			bool died();
			bool ateFood(Food *fd);
			void moveSnake(sf::Vector2<int> direction);

			sf::Vector2f getNextFoodLocation();

		private:
			sf::RenderWindow *screen;
			Random rand;

			bool updateLength;

			float movementScale;

			int snake_length;
			std::list<sf::Vector2<int>> snake_direction_list;
			sf::Vector2<int> lastDirection;
			std::vector<sf::RectangleShape> body;

			sf::Color colorBody;
			sf::Color colorHead;
	};

	}


#endif


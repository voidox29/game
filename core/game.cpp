

#include "game.h"
#include <cstdlib>
#include <iostream>
#include <memory>
#include <random>
namespace game {

// constructor
GameController::GameController(sf::RenderWindow *w) : snake(w) {
  screen = w;
  score = 0;
}

void GameController::start() {
  loadResources();
  // TODO
  gameLoop();
}

void GameController::gameLoop() {
  bool loopInvarient = true;
  sf::Vector2<int> direction(-1, 0);
  scale = 5;
  std::unique_ptr<Food> food =
      std::make_unique<Food>(screen, snake.getNextFoodLocation());
  while (loopInvarient) {
    setupScene();
    food->drawFood();
   while (const std::optional event = screen->pollEvent()) {
      if (const auto *key = event->getIf<sf::Event::KeyReleased>()) {
        if (key->code == sf::Keyboard::Key::Up) {
          direction = {0, -1};
        } else if (key->code == sf::Keyboard::Key::Down) {
          direction = {0, 1};
        } else if (key->code == sf::Keyboard::Key::Left) {
          direction = {-1, 0};
        } else if (key->code == sf::Keyboard::Key::Right) {
          direction = {1, 0};
        }
      }
      if (event->is<sf::Event::Closed>()) {
        exit(0);
      }
    } // event loop
    snake.moveSnake(direction);
    if (snake.died()) {
      // game over
      loopInvarient = false;
    }
    if (snake.ateFood(food.get())) {
      score++;
      food.reset(new Food(screen, snake.getNextFoodLocation()));
    }
    screen->display();
    screen->setFramerateLimit(60);
  }
} // gameLoop()

void GameController::setupScene() {
  screen->clear();
  snake.drawSnake();
}

bool checkCollision(const sf::RectangleShape &a, const sf::RectangleShape &b) {
  //return a.getGlobalBounds().intersects(b.getGlobalBounds());
  return a.getGlobalBounds().findIntersection(b.getGlobalBounds()).has_value();
}

sf::RectangleShape getRectangleAt(sf::Vector2f location, sf::Color color) {
  sf::RectangleShape box;
  box.setSize(sf::Vector2f(BOX_SIZE, BOX_SIZE));
  box.setPosition(location);
  box.setFillColor(color);
  return box;
}
void GameController::loadResources() {
  // TODO
}
sf::Font *GameController::getFont(Fonts font) { return &fontList[font]; }

} // namespace game



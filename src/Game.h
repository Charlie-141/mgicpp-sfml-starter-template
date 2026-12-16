
#ifndef SFML_GAME_H
#define SFML_GAME_H

#include <SFML/Graphics.hpp>

class Game
{
 public:
  Game(sf::RenderWindow& window);
  ~Game();
  bool init();
  void update(float dt);
  void render();
  void mouseButtonPressed(const sf::Event::MouseButtonPressed* event);
  void mouseButtonReleased(const sf::Event::MouseButtonReleased* event);
  void keyPressed(const sf::Event::KeyPressed* event);
  void keyReleased(const sf::Event::KeyReleased* event);

 private:
  sf::RenderWindow& window;
  
  sf::Texture background_texture;
  sf::Sprite background = sf::Sprite(background_texture);

  sf::Sprite* character = nullptr;
  sf::Sprite* passport = nullptr;

  sf::Texture* animals = new sf::Texture[3];
  sf::Texture* passports = new sf::Texture[3];

  bool should_accept = false;
  void newAnimal();

  
  sf::Sprite* dragged = nullptr;
  sf::Vector2f drag_offset;
  void dragSprite(sf::Sprite* sprite);
  void positionStamp(sf::Sprite* stamp);

 
  sf::Texture accept_button_texture;
  sf::Texture reject_button_texture;
  sf::Sprite* accept_button = nullptr;
  sf::Sprite* reject_button = nullptr;
  bool show_buttons = false;

 
  sf::Texture accept_stamp_texture;
  sf::Texture reject_stamp_texture;
  sf::Sprite* accept_stamp = nullptr;
  sf::Sprite* reject_stamp = nullptr;
  bool passport_accepted = false;
  bool passport_rejected = false;
};

#endif // SFML_GAME_H


#ifndef SFML_GAME_H
#define SFML_GAME_H

#include <SFML/Graphics.hpp>
#include "Menu.h"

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
  void newAnimal();
  void dragSprite(sf::Sprite* sprite);
  void acceptRejectMenu();
  void acceptRejectFollow(sf::Sprite* sprite);
  void expireDateFollow(sf::Sprite* sprite);
  bool passportCheck();

  void stateManager(int input);
  void resetGame();

  bool in_game = false;

  int lives = 3;
  int score = 0;

  bool accept_reject_menu_open = false;
  bool show_accept_reject = false;

  bool should_accept = false;
  bool accepted = false;

  sf::Sprite* dragged = nullptr;
  sf::Vector2f drag_offset;
 
  int days[10] = { 12, 11, 10 , 16, 13, 19, 9, 22, 6, 25};
  int months[10] = { 12, 11, 10 , 6, 4, 7, 9, 2, 1, 5 };
  int years[10] = { 2012, 2011, 2010 , 2060, 2422, 1975, 2009, 2024, 1902, 1567 };

  int date[3] = { 0, 0, 0 };

  int passportdate[3] = { 0, 0, 0 };

  bool forged;

  //controlls
  bool spaceKey = false;

  //sprites/textures
  sf::Sprite* character;
  sf::Sprite* passport;

  sf::Texture* animals = new sf::Texture[3];
  sf::Texture* passports = new sf::Texture[3];
  sf::Texture* forgedPassports = new sf::Texture[3];

  sf::Texture acceptOverlayTexture;
  sf::Sprite acceptOverlay = sf::Sprite(acceptOverlayTexture);

  sf::Texture rejectOverlayTexture;
  sf::Sprite rejectOverlay = sf::Sprite(rejectOverlayTexture);

  sf::Texture acceptTexture;
  sf::Sprite acceptButton = sf::Sprite(acceptTexture);

  sf::Texture rejectTexture;
  sf::Sprite rejectButton = sf::Sprite(rejectTexture);

 private:
  sf::RenderWindow& window;
  
  sf::Texture background_texture;
  sf::Sprite background = sf::Sprite(background_texture);

  sf::Color BackgroundColor = sf::Color::Black;

  //menus
  Menu MainMenu;
  Menu LoseMenu;
  Menu WinMenu;
  
  //text
  sf::Font Font;
  sf::Text ScoreText = sf::Text(Font, "NULL", 35);
  sf::Text LivesText = sf::Text(Font, "NULL", 35);

  sf::Text currentDate = sf::Text(Font, "NULL", 35);
  sf::Text passportExpireDate = sf::Text(Font, "NULL", 35);
};

#endif // SFML_GAME_H

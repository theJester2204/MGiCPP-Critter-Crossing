#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>

class Menu
{
 public:
  Menu();
  ~Menu();
  bool init();

  bool visibility = false;

  bool setFont(sf::String input_font);

  void setText(sf::Text& text, sf::String input_text, sf::Color color = sf::Color::White, int size = 150, int xpos = 0, int ypos = 0);

  bool isActive = false;

  bool optionsSelected[6] = { true, false, false, false, false, false };

  sf::Text MainText;
  sf::Text Options[6];

  sf::Color BackgroundColor = sf::Color::Black;

 private:
  sf::Font Font;

};
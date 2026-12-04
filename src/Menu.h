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

  void setText(sf::Text& text, sf::String input_text, sf::Color color = sf::Color::White, int size = 150, float xpos = 0.f, float ypos = 0.f);

  bool isActive = false;

  bool optionsSelected[6] = { true, false, false, false, false, false };

  sf::Text MainText = sf::Text(Font, "NULL", 35);
  sf::Text Options[6] = { sf::Text(Font, "NULL", 35) , sf::Text(Font, "NULL", 35) , sf::Text(Font, "NULL", 35) , sf::Text(Font, "NULL", 35) , sf::Text(Font, "NULL", 35) , sf::Text(Font, "NULL", 35) };

  sf::Color BackgroundColor = sf::Color::Black;

 private:
  sf::Font Font;

};
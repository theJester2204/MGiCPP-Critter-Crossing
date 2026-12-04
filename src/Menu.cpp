#pragma once
#include "Menu.h"
#include <iostream>

Menu::Menu()
{
    init();
}

Menu::~Menu()
{

}

bool Menu::init()
{
    if (!setFont("OpenSans-Bold.ttf"))
    {
        return false;
    }
    return true;
}

bool Menu::setFont(sf::String input_font)
{
    //currently broke due to sfml 3.0 changes, temp fix
    //if (!Font.openFromFile("../Data/Fonts/" + input_font))
    if (!Font.openFromFile("../Data/Fonts/OpenSans-Bold.ttf"))
    {
        std::cout << "font did not load \n";
        return false;
    }
    return true;
}


void Menu::setText(sf::Text& text, sf::String input_text, sf::Color color, int size, float xpos, float ypos)
{
    text.setString(input_text);
    text.setFont(Font);
    text.setCharacterSize(size);
    text.setFillColor(color);
    text.setPosition({ xpos, ypos });
}
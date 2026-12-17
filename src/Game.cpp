
#include "Game.h"
#include <iostream>
#include <random>

Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
  srand(time(NULL)); //seeds random number generator with the current time


}

Game::~Game()
{
	delete[] animals;
	delete[] passports;
	delete character;
	delete passport;
}

// We call this once after the game class is instantiated
bool Game::init()
{
	character = new sf::Sprite(animals[0]);
	passport = new sf::Sprite(passports[0]);

	// load font
	//sf::Font Font;
	if (!Font.openFromFile("../Data/Fonts/OpenSans-Bold.ttf"))
	{
		std::cout << "font did not load \n";
	}
	
	//background
	if (!background_texture.loadFromFile("../Data/Images/WhackaMole Worksheet/background.png"))
	{
		std::cout << "background did not load \n";
	}
	background.setTexture(background_texture, true);
	//penguin
	if (!animals[0].loadFromFile("../Data/Images/Critter Crossing/penguin.png"))
	{
		std::cout << "sprite did not load \n";
	}
	if (!passports[0].loadFromFile("../Data/Images/Critter Crossing/penguin passport.png"))
	{
		std::cout << "texture did not load \n";
	}
	if (!forgedPassports[0].loadFromFile("../Data/Images/Critter Crossing/forged passport - penguin.png"))
	{
		std::cout << "texture did not load \n";
	}
	//moose
	if (!animals[1].loadFromFile("../Data/Images/Critter Crossing/moose.png"))
	{
		std::cout << "sprite did not load \n";
	}
	if (!passports[1].loadFromFile("../Data/Images/Critter Crossing/moose passport.png"))
	{
		std::cout << "texture did not load \n";
	}
	if (!forgedPassports[1].loadFromFile("../Data/Images/Critter Crossing/forged passport - moose.png"))
	{
		std::cout << "texture did not load \n";
	}
	//elephant
	if (!animals[2].loadFromFile("../Data/Images/Critter Crossing/elephant.png"))
	{
		std::cout << "sprite did not load \n";
	}
	if (!passports[2].loadFromFile("../Data/Images/Critter Crossing/elephant passport.png"))
	{
		std::cout << "texture did not load \n";
	}
	if (!forgedPassports[2].loadFromFile("../Data/Images/Critter Crossing/forged passport - elephant.png"))
	{
		std::cout << "texture did not load \n";
	}
	//accept button
	if (!acceptTexture.loadFromFile("../Data/Images/Critter Crossing/accept button.png"))
	{
		std::cout << "texture did not load \n";
	}
	acceptButton.setTexture(acceptTexture, true);
	//reject button
	if (!rejectTexture.loadFromFile("../Data/Images/Critter Crossing/reject button.png"))
	{
		std::cout << "texture did not load \n";
	}
	rejectButton.setTexture(rejectTexture, true);
	//accept overlay
	if (!acceptOverlayTexture.loadFromFile("../Data/Images/Critter Crossing/accept.png"))
	{
		std::cout << "texture did not load \n";
	}
	acceptOverlay.setTexture(acceptOverlayTexture, true);
	//reject overlay
	if (!rejectOverlayTexture.loadFromFile("../Data/Images/Critter Crossing/reject.png"))
	{
		std::cout << "texture did not load \n";
	}
	rejectOverlay.setTexture(rejectOverlayTexture, true);

	//main menu set up
	MainMenu.setText(MainMenu.MainText, "Critter Crossing", sf::Color::Black, 100);
	MainMenu.MainText.setPosition({window.getSize().x / 2 - MainMenu.MainText.getGlobalBounds().size.x / 2, 100});

	MainMenu.setText(MainMenu.Options[0], "Play", sf::Color::Black, 50);
	MainMenu.Options[0].setPosition({ window.getSize().x / 4 - MainMenu.Options[0].getGlobalBounds().size.x / 2, 400 });

	MainMenu.setText(MainMenu.Options[1], "Quit", sf::Color::Black, 50);
	MainMenu.Options[1].setPosition({ 3 * window.getSize().x / 4 - MainMenu.Options[1].getGlobalBounds().size.x / 2, 400 });

	MainMenu.BackgroundColor = sf::Color(0, 104, 104);
	MainMenu.isActive = false;

	// lose menu set up
	LoseMenu.setText(LoseMenu.MainText, "You lose", sf::Color::Black, 100);
	LoseMenu.MainText.setPosition({ window.getSize().x / 2 - LoseMenu.MainText.getGlobalBounds().size.x / 2, 100 });

	LoseMenu.setText(LoseMenu.Options[0], "Play Again", sf::Color::Black, 50);
	LoseMenu.Options[0].setPosition({ window.getSize().x / 4 - LoseMenu.Options[0].getGlobalBounds().size.x / 2, 400 });

	LoseMenu.setText(LoseMenu.Options[1], "Main Menu", sf::Color::Black, 50);
	LoseMenu.Options[1].setPosition({ 3 * window.getSize().x / 4 - LoseMenu.Options[1].getGlobalBounds().size.x / 2, 400 });

	LoseMenu.setText(LoseMenu.Options[2], "Score: " + std::to_string(score), sf::Color::Black, 50);
	LoseMenu.Options[2].setPosition({ 2 * window.getSize().x / 4 - LoseMenu.Options[2].getGlobalBounds().size.x / 2, 300 });

	LoseMenu.BackgroundColor = sf::Color(255, 51, 51);
	LoseMenu.isActive = false;

	// win menu set up
	WinMenu.setText(WinMenu.MainText, "You win", sf::Color::Black, 100);
	WinMenu.MainText.setPosition({ window.getSize().x / 2 - WinMenu.MainText.getGlobalBounds().size.x / 2, 100 });

	WinMenu.setText(WinMenu.Options[0], "Play Again", sf::Color::Black, 50);
	WinMenu.Options[0].setPosition({ window.getSize().x / 4 - WinMenu.Options[0].getGlobalBounds().size.x / 2, 400 });

	WinMenu.setText(WinMenu.Options[1], "Main Menu", sf::Color::Black, 50);
	WinMenu.Options[1].setPosition({ 3 * window.getSize().x / 4 - WinMenu.Options[1].getGlobalBounds().size.x / 2, 400 });

	WinMenu.setText(WinMenu.Options[2], "Score: " + std::to_string(score), sf::Color::Black, 50);
	WinMenu.Options[2].setPosition({ 2 * window.getSize().x / 4 - WinMenu.Options[2].getGlobalBounds().size.x / 2, 300 });

	WinMenu.BackgroundColor = sf::Color(49, 189, 114);
	WinMenu.isActive = false;


	//score display
	ScoreText = (sf::Text(Font, "Score: " + std::to_string(score), 35));
	ScoreText.setFillColor(sf::Color::Black);
	ScoreText.setPosition({ float (3 * window.getSize().x / 4), 0.f });


	// lives display
	LivesText = (sf::Text(Font, "Lives: " + std::to_string(lives), 35));
	LivesText.setFillColor(sf::Color::Black);
	LivesText.setPosition({ float (3 * window.getSize().x / 4), 50.f });

	// current date
	currentDate = (sf::Text(Font, "Date: \n" + std::to_string(date[0]) + "." + std::to_string(date[1]) + "." + std::to_string(date[2]), 35));
	currentDate.setFillColor(sf::Color::Black);
	currentDate.setPosition({ float(3 * window.getSize().x / 4), 200.f });

	date[0] = days[rand() % 10];
	date[1] = months[rand() % 10];
	date[2] = years[rand() % 10];

	// passport expiration date
	passportExpireDate = (sf::Text(Font, "expires: \n" + std::to_string(passportdate[0]) + "." + std::to_string(passportdate[1]) + "." + std::to_string(passportdate[2]), 35));
	passportExpireDate.setFillColor(sf::Color::Black);
	passportExpireDate.setPosition({ float(3 * window.getSize().x / 4), 300.f });

	// set starting state
	stateManager(1);
	BackgroundColor = MainMenu.BackgroundColor;
	newAnimal();

	return true;
}

// Update runs after event polling and before rendering
// use it for everything that needs to update between frames
void Game::update(float dt)
{
	dragSprite(dragged);
	acceptRejectFollow(passport);
	expireDateFollow(passport);
	if (lives <= 0 && in_game) 
	{
		stateManager(4);
	}
	if (score >= 10 && in_game)
	{
		stateManager(3);
	}
}

// Runs after update, use it to tell the window what to draw this frame
void Game::render()
{
	if (in_game)
	{
		window.draw(background);
		window.draw(*character);
		window.draw(*passport);

		window.draw(passportExpireDate);

		if (show_accept_reject)
		{
			if (accepted)
			{
				window.draw(acceptOverlay);
			}
			else 
			{
				window.draw(rejectOverlay);
			}
		}
		if (accept_reject_menu_open)
		{
			window.draw(acceptButton);
			window.draw(rejectButton);
		}

		LivesText.setString("Lives: " + std::to_string(lives));
		window.draw(LivesText);

		ScoreText.setString("Score: " + std::to_string(score));
		window.draw(ScoreText);

		window.draw(currentDate);


	}
	if (MainMenu.isActive)
	{
		window.draw(background);

		window.draw(MainMenu.MainText);
		for (int i = 0; i < 2; i++)
		{
			window.draw(MainMenu.Options[i]);
		}
	}
	if (WinMenu.isActive)
	{
		window.draw(background);

		window.draw(WinMenu.MainText);
		for (int i = 0; i < 2; i++)
		{
			window.draw(WinMenu.Options[i]);
		}
	}
	if (LoseMenu.isActive)
	{
		window.draw(background);

		window.draw(LoseMenu.MainText);
		for (int i = 0; i < 2; i++)
		{
			window.draw(LoseMenu.Options[i]);
		}
	}
	
}

//Called by event polling when a MouseButtonPressed event is found
void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
	// Event contains mouse position and which button was clicked

	// Don't need to extract position to a variable like this, this is just to show you it's a Vector2i
	sf::Vector2i position = event->position;
	sf::Vector2f click = static_cast<sf::Vector2f>(event->position);

	// You can tell which button was pressed by comparing it to SFML's definitions of mouse buttons
	if (MainMenu.isActive)
	{
		if (event->button == sf::Mouse::Button::Left)
		{
			if (MainMenu.Options[0].getGlobalBounds().contains(click)) { stateManager(2); }
			if (MainMenu.Options[1].getGlobalBounds().contains(click)) { window.close(); }
		}
	}
	if (WinMenu.isActive)
	{
		if (event->button == sf::Mouse::Button::Left)
		{
			if (WinMenu.Options[0].getGlobalBounds().contains(click)) { stateManager(2); }

			if (WinMenu.Options[1].getGlobalBounds().contains(click)) { stateManager(1); }
		}
	}
	if (LoseMenu.isActive)
	{
		if (event->button == sf::Mouse::Button::Left)
		{
			if (LoseMenu.Options[0].getGlobalBounds().contains(click)) { stateManager(2); }

			if (LoseMenu.Options[1].getGlobalBounds().contains(click)) { stateManager(1); }
		}
	}
	if (in_game)
	{
		if (event->button == sf::Mouse::Button::Left)
		{
			sf::Vector2f click = static_cast<sf::Vector2f>(event->position);
			if (passport->getGlobalBounds().contains(click))
			{
				dragged = passport;
				drag_offset = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window)) - passport->getGlobalBounds().position;
			}
			if (acceptButton.getGlobalBounds().contains(click) && accept_reject_menu_open)
			{
				accepted = true;
				show_accept_reject = true;
			}
			if (rejectButton.getGlobalBounds().contains(click) && accept_reject_menu_open)
			{
				accepted = false;
				show_accept_reject = true;
			}
			accept_reject_menu_open = false;
		}
		if (event->button == sf::Mouse::Button::Right)
		{
			sf::Vector2f click = static_cast<sf::Vector2f>(event->position);
			acceptRejectMenu();
		}
	}
}

//Called by event polling when a MouseButtonReleased event is found
void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
	//Works the same as MouseButtonPressed
	if (event->button == sf::Mouse::Button::Left)
	{
		if (show_accept_reject && passport->getPosition().x < 100 && passport->getPosition().y < 100)
		{
			if (!passportCheck()) lives--;
			else score++;
			newAnimal();
		}
		//check passport location when mouse button is released
		//std::cout << "\n" << passport->getPosition().x << ", " << passport->getPosition().y;
		dragged = nullptr;
	}
}

// Called by event polling when a KeyPressed event is found
void Game::keyPressed(const sf::Event::KeyPressed* event)
{
	// You can tell which button was pressed by the scancode to SFML's definitions of keyboard keys
	if (event->scancode == sf::Keyboard::Scancode::Space)
	{
		newAnimal();
	}

}

// Called by event polling when a KeyReleased event is found
void Game::keyReleased(const sf::Event::KeyReleased* event)
{
	// Works the same way as KeyPressed
	if (event->scancode == sf::Keyboard::Scancode::Space)
	{
		
	}

}


void Game::newAnimal() 
{
	int passport_index = rand() % 3;
	int animal_index = rand() % 3;
	forged = false;

	if (animal_index != passport_index && rand() % 3 == 0) animal_index = passport_index;
	if (rand() % 4 == 0)
	{
		forged = true;
		animal_index = passport_index;
	}
	passportdate[0] = date[0] + ((rand() % 10) - 5);
	passportdate[1] = rand() % 12;
	passportdate[2] = date[2] + ((rand() % 10) - 5);
	if (passportdate[0] < 1) passportdate[0] == 1;
	if (passportdate[1] < 1) passportdate[1] == 1;
	if (passportdate[2] < 1) passportdate[2] == 1;
	if (passportdate[2] < date[2] && forged) passportdate[2] = date[2] + (rand() % 5) + 1;

	passportExpireDate = (sf::Text(Font, "expires: \n" + std::to_string(passportdate[0]) + "." + std::to_string(passportdate[1]) + "." + std::to_string(passportdate[2]), 35));
	passportExpireDate.setFillColor(sf::Color::Black);
	passportExpireDate.setPosition({ float(3 * window.getSize().x / 4), 300.f });

	show_accept_reject = false;
	accepted = false;
	should_accept = true;

	//if wrong picture
	if (animal_index != passport_index)
	{
		should_accept = false;
	}
	//if passport expiration year has passed
	else if (passportdate[2] < date[2])
	{
		should_accept = false;
	}
	//if it is the passport expiration year and the month has passed
	else if (passportdate[2] == date[2] && passportdate[1] < date[1])
	{
		should_accept = false;
	}
	//if it is the passport expiration year and month but the day has passed
	else if (passportdate[2] == date[2] && passportdate[1] == date[1] && passportdate[0] < date[0])
	{
		should_accept = false;
	}
	else if (forged)
	{
		should_accept = false;
	}

	if (forged)
	{
		passport->setTexture(forgedPassports[passport_index], true);
		passport->setScale({ 0.6, 0.6 });
		passport->setPosition(sf::Vector2f(window.getSize().x / 2, window.getSize().y / 3));
	}
	else
	{
		passport->setTexture(passports[passport_index], true);
		passport->setScale({ 0.6, 0.6 });
		passport->setPosition(sf::Vector2f(window.getSize().x / 2, window.getSize().y / 3));
	}
	character->setTexture(animals[animal_index], true);
	character->setScale({1.8, 1.8});
	character->setPosition(sf::Vector2f(window.getSize().x / 12, window.getSize().y / 12));

}


void Game::dragSprite(sf::Sprite* sprite) 
{
	if (sprite != nullptr)
	{
		sf::Vector2f mouse_position = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));

		sf::Vector2f drag_position = mouse_position - drag_offset;
		sprite->setPosition({ drag_position.x, drag_position.y });

	}
}

void Game::acceptRejectMenu()
{
	accept_reject_menu_open = true;

	sf::Vector2f mouse_position = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));

	acceptButton.setPosition({ mouse_position.x , mouse_position.y - 60 });
	rejectButton.setPosition({ mouse_position.x , mouse_position.y + 60 });
}

void Game::acceptRejectFollow(sf::Sprite* sprite)
{
	acceptOverlay.setPosition({ sprite->getPosition().x + 30 , sprite->getPosition().y + 30 });
	rejectOverlay.setPosition({ sprite->getPosition().x + 20 , sprite->getPosition().y + 40 });
}

void Game::expireDateFollow(sf::Sprite* sprite)
{
	passportExpireDate.setPosition({ sprite->getPosition().x + 110 , sprite->getPosition().y + 220 });
}

bool Game::passportCheck() 
{
	if (should_accept == accepted)
	{
		return true;
	}
	return false;
}

void Game::stateManager(int input)
{
	switch (input)
	{
	case 1:
		// main menu
		MainMenu.isActive = true;
		in_game = false;
		WinMenu.isActive = false;
		LoseMenu.isActive = false;
		BackgroundColor = MainMenu.BackgroundColor;
		break;
	case 2:
		// game
		MainMenu.isActive = false;
		in_game = true;
		WinMenu.isActive = false;
		LoseMenu.isActive = false;

		resetGame();
		newAnimal();
		BackgroundColor = sf::Color(255, 200, 50);
		break;
	case 3:
		// win
		MainMenu.isActive = false;
		in_game = false;
		WinMenu.isActive = true;
		LoseMenu.isActive = false;

		BackgroundColor = WinMenu.BackgroundColor;
		WinMenu.setText(WinMenu.Options[2], "Score: " + std::to_string(score), sf::Color::Black, 50, WinMenu.Options[2].getPosition().x, WinMenu.Options[2].getPosition().y);
		break;
	case 4:
		//loss
		MainMenu.isActive = false;
		in_game = false;
		WinMenu.isActive = false;
		LoseMenu.isActive = true;

		BackgroundColor = LoseMenu.BackgroundColor;
		LoseMenu.setText(LoseMenu.Options[2], "Score: " + std::to_string(score), sf::Color::Black, 50, LoseMenu.Options[2].getPosition().x, LoseMenu.Options[2].getPosition().y);
		break;
	}
}

void Game::resetGame()
{
	lives = 3;
	score = 0;
	date[0] = days[rand() % 10];
	date[1] = months[rand() % 10];
	date[2] = years[rand() % 10];
	currentDate = (sf::Text(Font, "Date: \n" + std::to_string(date[0]) + "." + std::to_string(date[1]) + "." + std::to_string(date[2]), 35));
	currentDate.setFillColor(sf::Color::Black);
	currentDate.setPosition({ float(3 * window.getSize().x / 4), 200.f });
}
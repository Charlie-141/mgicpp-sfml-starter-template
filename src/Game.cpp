
#include "Game.h"
#include <iostream>

Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
  srand(time(NULL)); //seeds random number generator with the current time
}

Game::~Game()
{
	delete character;
	delete passport;
	delete[] animals;
	delete[] passports;
	delete accept_button;
	delete reject_button;
	delete accept_stamp;
	delete reject_stamp;
}

// We call this once after the game class is instantiated
bool Game::init()
{
	// load animals
	if (!animals[0].loadFromFile("../Data/Images/Critter Crossing/penguin.png"))
	{
		std::cout << "Penguin did not load\n";
		return false;
	}
	if (!animals[1].loadFromFile("../Data/Images/Critter Crossing/elephant.png"))
	{
		std::cout << "Elephant did not load\n";
		return false;
	}
	if (!animals[2].loadFromFile("../Data/Images/Critter Crossing/moose.png"))
	{
		std::cout << "Moose did not load\n";
		return false;
	}

	// load passports 
	if (!passports[0].loadFromFile("../Data/Images/Critter Crossing/penguin passport.png"))
	{
		std::cout << "Penguin passport did not load\n";
		return false;
	}
	if (!passports[1].loadFromFile("../Data/Images/Critter Crossing/elephant passport.png"))
	{
		std::cout << "Elephant passport did not load\n";
		return false;
	}
	if (!passports[2].loadFromFile("../Data/Images/Critter Crossing/moose passport.png"))
	{
		std::cout << "Moose passport did not load\n";
		return false;


	}

	
	character = new sf::Sprite(animals[0]);
	passport = new sf::Sprite(passports[0]);

	if (!accept_stamp_texture.loadFromFile("../Data/Images/Critter Crossing/accept.png"))
	{
		std::cout << "Accept stamp did not load\n";
		return false;
	}
	accept_stamp = new sf::Sprite(accept_stamp_texture);

	if (!reject_stamp_texture.loadFromFile("../Data/Images/Critter Crossing/reject.png"))
	{
		std::cout << "reject stamp did not load\n";
		return false;
	}
	reject_stamp = new sf::Sprite(reject_stamp_texture);

	newAnimal();

	if (!accept_button_texture.loadFromFile("../Data/Images/Critter Crossing/accept button.png"))
	{
		std::cout << "Accept button did not load\n";
		return false;
	}
	accept_button = new sf::Sprite(accept_button_texture);

	if (!reject_button_texture.loadFromFile("../Data/Images/Critter Crossing/reject button.png"))
	{
		std::cout << "Reject button did not load\n";
		return false;
	}
	reject_button = new sf::Sprite(reject_button_texture);

	return true; 
	
}



void Game::newAnimal()
{
	int animal_index = rand() % 3;
	int passport_index = rand() % 3;

	if (animal_index == passport_index)
	{
		should_accept = true;
	}
	else
	{
		should_accept = false;
	}

	character->setTexture(animals[animal_index], true);
	character->setScale({ 1.8f, 1.8f });
	character->setPosition(sf::Vector2f(window.getSize().x / 12.0f, window.getSize().y / 12.0f));

	passport->setTexture(passports[passport_index], true);
	passport->setScale({ 0.6f, 0.6f });
	passport->setPosition(sf::Vector2f(window.getSize().x / 2.0f, window.getSize().y / 3.0f));
}

void Game::dragSprite(sf::Sprite* sprite)
{
	if (sprite != nullptr)
	{
		sf::Vector2i mouse_position = sf::Mouse::getPosition(window);
		sf::Vector2f mouse_positionf = static_cast<sf::Vector2f>(mouse_position);

		sf::Vector2f drag_position = mouse_positionf - drag_offset;
		sprite->setPosition(drag_position);
	}

	
}

void Game::positionStamp(sf::Sprite* stamp)
{
	sf::Vector2f passport_position = passport->getPosition();
	sf::Vector2f passport_size = passport->getGlobalBounds().size;
	sf::Vector2f stamp_size = stamp->getGlobalBounds().size;

	float x = passport_position.x + passport_size.x / 2.0f - stamp_size.x / 2.0f;
	float y = passport_position.y + passport_size.y / 4.0f - stamp_size.y / 2.0f;

	stamp->setPosition({ x, y });
}

// Update runs after event polling and before rendering
// use it for everything that needs to update between frames
void Game::update(float dt)
{
	dragSprite(dragged);
	positionStamp(accept_stamp);
	positionStamp(reject_stamp);
}

// Runs after update, use it to tell the window what to draw this frame
void Game::render()
{
	window.draw(*character);
	window.draw(*passport);

	if (passport_accepted)
	{
		window.draw(*accept_stamp);
	}
	if (passport_rejected)
	{
		window.draw(*reject_stamp);
	}

	if (show_buttons)
	{
		window.draw(*accept_button);
		window.draw(*reject_button);
	}
}

//Called by event polling when a MouseButtonPressed event is found
void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
	if (event->button == sf::Mouse::Button::Left)
	{
		sf::Vector2f click = static_cast<sf::Vector2f>(event->position);

		if (show_buttons && accept_button->getGlobalBounds().contains(click))
		{
			passport_accepted = true;
			passport_rejected = false;
			show_buttons = false;
		}
		else if (show_buttons && reject_button->getGlobalBounds().contains(click))
		{
			passport_rejected = true;
			passport_accepted = false;
			show_buttons = false;
		}
		else if (passport->getGlobalBounds().contains(click))
		{
			dragged = passport;
			drag_offset = click - passport->getPosition();
		}
	}

	if (event->button == sf::Mouse::Button::Right)
	{
		sf::Vector2f click = static_cast<sf::Vector2f>(event->position);
		show_buttons = !show_buttons;

		accept_button->setPosition(click);

		float button_height = accept_button->getGlobalBounds().size.y;
		reject_button->setPosition({ click.x, click.y + button_height });
	}
}

void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
	if (event->button == sf::Mouse::Button::Left)
	{
		dragged = nullptr;
	}
}

// Called by event polling when a KeyPressed event is found
void Game::keyPressed(const sf::Event::KeyPressed* event)
{
	// You can tell which button was pressed by the scancode to SFML's definitions of keyboard keys
	if (event->scancode == sf::Keyboard::Scancode::W)
	{
		// W was pressed
	}

}

// Called by event polling when a KeyReleased event is found
void Game::keyReleased(const sf::Event::KeyReleased* event)
{
	// Works the same way as KeyPressed
	if (event->scancode == sf::Keyboard::Scancode::W)
	{
		// W was released
	}

}



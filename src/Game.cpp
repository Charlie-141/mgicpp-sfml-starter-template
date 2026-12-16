#include "Game.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>

Game::Game(sf::RenderWindow& game_window)
    : window(game_window)
{
    srand(time(NULL)); 
}


Game::~Game()
{
   
    delete character;
    delete passport;
    delete accept_button;
    delete reject_button;
    delete accept_stamp;
    delete reject_stamp;
    delete TitleText;
    delete StartText;
    delete QuitText;
    delete HUDText;
    delete message_text;
    delete[] animals;
    delete[] passports;
}


bool Game::init()
{
    
    if (!background_texture.loadFromFile("../Data/Images/WhackaMole Worksheet/background.png"))
    {
      std::cout << "background did not load\n";
        return false;
    }
    background.setTexture(background_texture, true);

   
    if (!animals[0].loadFromFile("../Data/Images/Critter Crossing/penguin.png"))
    {
      std::cout << "penguin did not load\n";
        return false;
    }
    if (!animals[1].loadFromFile("../Data/Images/Critter Crossing/elephant.png"))
    {
      std::cout << "elephant did not load\n";
        return false;
    }
    if (!animals[2].loadFromFile("../Data/Images/Critter Crossing/moose.png"))
    {
      std::cout << "moose did not load\n";
        return false;
    }

    
    if (!passports[0].loadFromFile("../Data/Images/Critter Crossing/penguin passport.png"))
    {
      std::cout << "penguin passport did not load\n";
        return false;
    }
    if (!passports[1].loadFromFile("../Data/Images/Critter Crossing/elephant passport.png"))
    {
      std::cout << "elephant passport did not load\n";
        return false;
    }
    if (!passports[2].loadFromFile("../Data/Images/Critter Crossing/moose passport.png"))
    {
       std::cout << "moose passport did not load\n";
        return false;
    }

    character = new sf::Sprite(animals[0]);
    passport = new sf::Sprite(passports[0]);

    
    if (!accept_button_texture.loadFromFile("../Data/Images/Critter Crossing/accept button.png"))
    {
      std::cout << "accept button did not load\n";
        return false;
    }
    accept_button = new sf::Sprite(accept_button_texture);

    if (!reject_button_texture.loadFromFile("../Data/Images/Critter Crossing/reject button.png"))
    {
      std::cout << "reject button did not load\n";
        return false;
    }
    reject_button = new sf::Sprite(reject_button_texture);

   
    if (!accept_stamp_texture.loadFromFile("../Data/Images/Critter Crossing/accept.png"))
    {
       std::cout << "accept stamp did not load\n";
        return false;
    }
    accept_stamp = new sf::Sprite(accept_stamp_texture);

    if (!reject_stamp_texture.loadFromFile("../Data/Images/Critter Crossing/reject.png"))
    {
      std::cout << "reject stamp did not load\n";
        return false;
    }
    reject_stamp = new sf::Sprite(reject_stamp_texture);

    
    
    if (!font.openFromFile("../Data/Fonts/OpenSans-Bold.ttf"))
    {
        std::cout << "font did not load\n";
        return false;
    }

    TitleText = new sf::Text(font, "Critter Crossing", 80);
    TitleText->setFillColor(sf::Color::Black);
    centreText(TitleText, 150.0f);

    StartText = new sf::Text(font, "Start Game", 50);
    StartText->setFillColor(sf::Color::Black);
    centreText(StartText, 340.0f);

    QuitText = new sf::Text(font, "Quit", 50);
    QuitText->setFillColor(sf::Color::Black);
    centreText(QuitText, 440.0f);

    HUDText = new sf::Text(font, "", 30);
    HUDText->setFillColor(sf::Color::Black);
    HUDText->setPosition({ 770.0f, 20.0f });

    message_text = new sf::Text(font, "", 60);

    return true;
}


void Game::startGame()
{
    
    score = 0;
    updateHud();
    newAnimal();
    state = PLAYING;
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

    passport_accepted = false;
    passport_rejected = false;
    passport_returned = false;
    show_buttons = false;
    dragged = nullptr;
}


void Game::dragSprite(sf::Sprite* sprite)
{
    if (sprite != nullptr)
    {
        sf::Vector2i mouse_position = sf::Mouse::getPosition(window);
        sf::Vector2f mouse_positionf =  static_cast<sf::Vector2f>(mouse_position);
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


void Game::checkPassport()
{
   sf::Vector2f position = passport->getPosition();
   bool in_corner = position.x < window.getSize().x / 3.0f && position.y < window.getSize().y / 3.0f;
   bool is_stamped = passport_accepted || passport_rejected;

    if (in_corner && is_stamped)
    {
       
        if (passport_accepted == should_accept)
        {
           score++;
           message_text->setString("Correct!");
           message_text->setFillColor(sf::Color(0, 120, 0));
        }
        else
        {
            lives--;
            message_text->setString("Wrong!");
            message_text->setFillColor(sf::Color::Red);
        }

        centreText(message_text, 320.0f);
        updateHud();
        passport_returned = true;
        show_buttons = false;
        message_timer = 1.5f;
    }
}


void Game::updateHud()
{
    HUDText->setString("Lives: " + std::to_string(lives) + "   Score: " + std::to_string(score) + "/" + std::to_string(WinScore));
}


void Game::centreText(sf::Text* text, float y)
{
    float text_width = text->getGlobalBounds().size.x;
    text->setPosition({ window.getSize().x / 2.0f - text_width / 2.0f, y });
}


void Game::update(float dt)
{
    if (state != PLAYING)
    {
      return;
    }

    if (passport_returned)
    {
       

        message_timer -= dt;

        if (message_timer <= 0.0f)
        {
            if (lives <= 0)
            {
              state = LOSE;
            }
            else if (score >= WinScore)
            {
               state = WIN;
            }
            else
            {
              newAnimal();
            }
        }
    }
    else
    {
        dragSprite(dragged);
        positionStamp(accept_stamp);
        positionStamp(reject_stamp);
    }
}

void Game::render()
{
    window.draw(background);

    if (state == PLAYING)
    {
       window.draw(*character);

        if (passport_returned)
        {
         window.draw(*message_text);
        }
        else
        {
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

           window.draw(*HUDText);
    }
    else
    {
        
        if (state == MENU)
        {
          TitleText->setString("Critters Crossing");
        }
        else if (state == WIN)
        {
          TitleText->setString("You Win!");
        }
        else
        {
         TitleText->setString("Game Over");
        }

        centreText(TitleText, 150.0f);
        window.draw(*TitleText);
        window.draw(*StartText);
        window.draw(*QuitText);
    }
}


void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
    sf::Vector2f click =  static_cast<sf::Vector2f>(event->position);


    if (state != PLAYING)
    {
       if (event->button == sf::Mouse::Button::Left)
        {
           if (StartText->getGlobalBounds().contains(click))
            {
                startGame();
            }
            else if (QuitText->getGlobalBounds().contains(click))
            {
                window.close();
            }
        }
        return;
    }

    // ignore clicks when in between game states
    if (passport_returned)
    {
      return;
    }

   
    if (event->button == sf::Mouse::Button::Left)
    {
        if  (show_buttons && accept_button->getGlobalBounds().contains(click))
        {
            passport_accepted = true;
            passport_rejected = false;
            show_buttons = false;
        }
        else if(show_buttons && reject_button->getGlobalBounds().contains(click))
        {
            passport_rejected = true;
            passport_accepted = false;
            show_buttons = false;
        }
        else if(passport->getGlobalBounds().contains(click))
        {
            dragged = passport;
            drag_offset = click - passport->getPosition();
        }
    }

   
    if(event->button == sf::Mouse::Button::Right)
    {
       show_buttons = !show_buttons;

       accept_button->setPosition(click);

        float button_height = accept_button->getGlobalBounds().size.y;
        reject_button->setPosition({ click.x, click.y + button_height });
    }
}


void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
  if(event->button == sf::Mouse::Button::Left)
    {
     
      if (dragged == passport)
        {
          dragged = nullptr;
          checkPassport();
        }
    }
}


void Game::keyPressed(const sf::Event::KeyPressed* event)
{
    
    if (event->scancode == sf::Keyboard::Scancode::Escape)
    {
      state = MENU;
    }
}


void Game::keyReleased(const sf::Event::KeyReleased* event)
{

}

#include "Game.h"
#include "Tile.h"
#include <iostream>

Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
  
}

Game::~Game()
{
    
}

bool Game::init()
{
    board = std::make_shared<Board>(window);
    board->init();   

    if (!font.openFromFile("../Data/Fonts/OpenSans-Bold.tt"))
    {
        return false;
    }
    host_text = std::make_unique<sf::Text>(font, "Host Game", 50);
    join_text = std::make_unique<sf::Text>(font, "Join Game", 50);

    return true;
}

void Game::update(float dt)
{

}

void Game::render()
{
    board->render();   

    if (game_state == MENU)
    {
        window.draw(*host_text);
        window.draw(*join_text);
    }
}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
    //board->mouseButtonPressed(event);
    if (game_state == MENU)
    {
        if (host_text->getGlobalBounds().contains(sf::Vector2f(event->position)))
        {
            game_state = GAME;
            std::cout << "Creating Server.\n";
            server = std::make_unique<Server>();
            server->init();
            server->run();
        }
        else if (join_text->getGlobalBounds().contains(sf::Vector2f(event->position)))
        {
            game_state = GAME;
            std::cout << "Attempting to connect to Server.\n";
            client = std::make_unique<Client>();
            client->connect();
        }
    }
}

void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
    board->mouseButtonReleased(event);    
}

void Game::keyPressed(const sf::Event::KeyPressed* event)
{

}

void Game::keyReleased(const sf::Event::KeyReleased* event)
{

}

void Game::mouseMoved(const sf::Event::MouseMoved* event)
{
    board->mouseMoved(event);
}





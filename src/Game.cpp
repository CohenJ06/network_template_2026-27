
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

    font.openFromFile("../Data/Fonts/OpenSans-Bold.ttf");       
    host_text = std::make_unique<sf::Text>(font, "Host Game", 50);
    join_text = std::make_unique<sf::Text>(font, "Join Game", 50);

    host_text->setPosition({ 950.f, 280.f });
    join_text->setPosition({ 950.f, 420.f });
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
    
    if (game_state == MENU)
    {
        if (host_text->getGlobalBounds().contains(sf::Vector2f(event->position)))
        {
            game_state = GAME;
            std::cout << "Creating Server.\n";
            server = std::make_unique<Server>();
            server->init();
            //server->run();
            server_thread = std::thread([this] {server->run();});
            server_thread.detach();
        }
        else if (join_text->getGlobalBounds().contains(sf::Vector2f(event->position)))
        {
            game_state = GAME;
            std::cout << "Attempting to connect to Server.\n";
            client = std::make_unique<Client>();
            client->connect();
            if (client->connected)
            {
                client_thread = std::thread([this] {client->run();});
                client_thread.detach();
            }
            //client->run();
        }
    }
    else 
    {
        board->mouseButtonPressed(event);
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





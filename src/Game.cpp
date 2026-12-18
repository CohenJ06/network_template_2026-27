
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
    sf::Packet packet;
    while ((server && server->poll(packet)) || (client && client->poll(packet)))
    {
        std::uint8_t type;
        if (!(packet >> type)) continue;

        if (type == static_cast<std::uint8_t>(MsgType::Move))
        {
            std::int32_t fx, fy, tx, ty;
            if (packet >> fx >> fy >> tx >> ty)
                board->applyRemoteMove({ fx, fy }, { tx, ty });
        }
        else if (type == static_cast<std::uint8_t>(MsgType::Chat))
        {
            std::string text;
            if (packet >> text)
            {
                std::cout << "Opponent:" << text << std::endl;
            }
        }
    }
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
            server_thread = std::thread([this] {server->run();});
            server_thread.detach();

            board->setLocalPlayer(RED);
            board->setMoveCallback([this](sf::Vector2i from, sf::Vector2i to) {sf::Packet p = makeMovePacket(from, to);
            server->sendPacket(p);});
            startConsoleChat();
        }
        else if (join_text->getGlobalBounds().contains(sf::Vector2f(event->position)))
        {
            std::cout << "Attempting to connect to Server.\n";
            client = std::make_unique<Client>();
            client->connect();
            if (client->connected)
            {
                game_state = GAME;
                client_thread = std::thread([this] {client->run();});
                client_thread.detach();
                board->setLocalPlayer(BLACK);
                board->setMoveCallback([this](sf::Vector2i from, sf::Vector2i to) 
                { sf::Packet p = makeMovePacket(from, to); client->sendPacket(p); });
                startConsoleChat();
            }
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

void Game::startConsoleChat()
{
    if (chat_started)
    {
        return;
    }
    chat_started = true;

    std::thread([this] {
        std::string line;
        while (std::getline(std::cin, line))
        {
            if (line.empty()) continue;
            sf::Packet p = makeChatPacket(line);
            if (server)
                {
                    server->sendPacket(p);
                }
            else if (client)
            {
                client->sendPacket(p);
            }
        }
        }).detach();
}




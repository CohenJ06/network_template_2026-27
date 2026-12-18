
#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include<thread>
#include "Board.h"
#include"Server.h"
#include"Client.h"
#include <SFML/Network.hpp>
#include <cstdint>
#include <string>

enum GameState {MENU, GAME};
enum class MsgType : std::uint8_t {Move, Chat};

inline sf::Packet makeMovePacket(sf::Vector2i from, sf::Vector2i to)
{
	sf::Packet p;
	p << static_cast<std::uint8_t>(MsgType::Move)
		<< static_cast<std::int32_t>(from.x) << static_cast<std::int32_t>(from.y)
		<< static_cast<std::int32_t>(to.x) << static_cast<std::int32_t>(to.y);
	return p;
}
inline sf::Packet makeChatPacket(const std::string& text)
{
	sf::Packet p;
	p << static_cast<std::uint8_t> (MsgType::Chat) << text;
	return p;
}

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
	void mouseMoved(const sf::Event::MouseMoved* event);
	void startConsoleChat();

 private:
	sf::RenderWindow& window;
	std::shared_ptr<Board> board;
	std::thread server_thread;
	std::thread client_thread;
	std::unique_ptr<Server> server;
	std::unique_ptr<Client> client;

	bool chat_started = false;

	GameState game_state = MENU;

	sf::Font font;
	std::unique_ptr<sf::Text> host_text;
	std::unique_ptr<sf::Text> join_text;
};


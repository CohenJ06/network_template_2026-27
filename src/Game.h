
#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include<thread>
#include "Board.h"
#include"Server.h"
#include"Client.h"

enum GameState {MENU, GAME};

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

 private:
	sf::RenderWindow& window;
	std::shared_ptr<Board> board;
	std::thread server_thread;
	std::thread client_thread;
	std::unique_ptr<Server> server;
	std::unique_ptr<Client> client;

	GameState game_state = MENU;

	sf::Font font;
	std::unique_ptr<sf::Text> host_text;
	std::unique_ptr<sf::Text> join_text;
};


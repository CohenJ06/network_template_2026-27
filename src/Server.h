#pragma once

#include <SFML/Network.hpp>

#include <thread>

#include <vector>

#include <iostream>

#include <mutex>

#include <queue>

#include <memory>

class Server {

public:
	void init();
	void run();
	void listen(sf::TcpSocket& c_socket);
	void sendPacket(sf::Packet& packet);
	void relay(sf::Packet& packet, sf::TcpSocket& from);
	bool poll(sf::Packet& out);


private:
	std::vector<std::thread>workers;
	std::vector<std::unique_ptr<sf::TcpSocket>> connections;

	std::unique_ptr<sf::TcpListener> listener;

	bool running = true;
	std::mutex mutex;

	std::queue<sf::Packet> incoming;
	std::mutex incoming_mutex;






};


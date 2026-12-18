#pragma once

#include <SFML/Network.hpp>

#include <iostream> 

#include <atomic>

#include <thread>

#include <mutex>

#include <queue>

#include <memory>

class Client
{
	public:
		void connect();
		//void input();
		void run();
		void sendPacket(sf::Packet& packet);
		bool poll(sf::Packet& out);
		std::atomic<bool> running = false;
		std::atomic<bool> connected = false;
		
	private:
		std::unique_ptr<sf::TcpSocket> socket;
		std::queue<sf::Packet> incoming;
		std::mutex incoming_mutex;
};


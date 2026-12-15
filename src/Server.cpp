
#include "Server.h"
#include "Tile.h"
#include <iostream>

void Server::init()
{
	if (listener == nullptr)
	{
		listener = std::make_unique<sf::TcpListener>();
	}
	if (listener->listen(53000) != sf::Socket::Status::Done)
	{
		std::cout << "Coudln't biond listener to port 53000.\n";
	}
}
void Server::run()
{
	while (running) 
	{
		sf::TcpSocket& c_sock = *connections.emplace_back(std::make_unique<sf::TcpSocket>());
	}
}



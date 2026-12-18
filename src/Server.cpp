
#include "Server.h"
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
	//std::thread input_thread([&] {input(); });
	//input_thread.detach();

	while (running) 
	{
		sf::TcpSocket& c_sock = *connections.emplace_back(std::make_unique<sf::TcpSocket>());
		
		if (listener->accept(c_sock) != sf::Socket::Status::Done)
		{
			connections.pop_back();
			std::cout << "Connection failed on server side \n";
			continue;
		}
		std::cout << "Client connected @ " << c_sock.getRemotePort() << std::endl;

		workers.emplace_back([&] {
			listen(c_sock);
			std::cout << "Disconnect detected\n";
			std::lock_guard<std::mutex>lck(mutex);
			for (int i = 0; i < connections.size(); i++)
			{
				if (connections[i]->getRemotePort() == c_sock.getRemotePort())
				{
					connections.erase(std::next(connections.begin(), i));
					break;
				}
			}
			});
		workers.back().detach();
	}


}
//void Server::input() 
//{
//	while (running)
//	{
//		std::string str;
//		std::getline(std::cin, str);
//		std::cin.clear();
//
//		std::lock_guard<std::mutex> lck(mutex);	
//		for (std::unique_ptr<sf::TcpSocket>& connection : connections)
//		{
//			connection->send(reinterpret_cast<char*>(str.data()), str.length());
//		}
//	}
//
//
//}

//void Server::listen(sf::TcpSocket& c_socket)
//{
//	bool continue_receiving = true;
//
//	char data[1028];
//	std::size_t received;
//
//	while (continue_receiving)
//	{
//		sf::Socket::Status status = c_socket.receive(data, 1028, received);
//
//		if (status == sf::Socket::Status::Disconnected)
//		{
//			continue_receiving = false;
//			std::cout << "Disconnected\n";
//		}
//		if (received < 1028) { data[received] = '\0'; }
//		relay(data, c_socket);
//
//		std::cout << reinterpret_cast<char*>(data) << std::endl;
//	}
//
//	c_socket.disconnect();
//}
//void Server::relay(std::string buffer, sf::TcpSocket& c_socket) 
//{
//	char* message = reinterpret_cast<char*>(buffer.data());
//	std::lock_guard<std::mutex> lck(mutex);
//	for (std::unique_ptr<sf::TcpSocket>& connection : connections)
//	{
//		if (connection->getRemotePort() != c_socket.getRemotePort())
//		{
//			connection->send(message, buffer.size());
//		}
//	}
//}

void Server::listen(sf::TcpSocket& c_socket)
{
	while (true)
	{
		sf::Packet packet;
		if (c_socket.receive(packet) != sf::Socket::Status::Done)
			break;
		{
			std::lock_guard<std::mutex> lck(incoming_mutex);
			incoming.push(packet);
		}
		relay(packet, c_socket);
	}
	c_socket.disconnect();
}

void Server::relay(sf::Packet& packet, sf::TcpSocket& from)
{
	std::lock_guard<std::mutex> lck(mutex);
	for (auto& connection : connections)
	{
		if (connection.get() != &from)
		{
			connection->send(packet);
		}
	}
}
void Server::sendPacket(sf::Packet& packet)
{
	std::lock_guard<std::mutex> lck(mutex);
	for (auto& connection : connections)
	{
			connection->send(packet);
	}
}
bool Server::poll(sf::Packet& out)
{
	std::lock_guard<std::mutex> lck(incoming_mutex);
	if (incoming.empty())return false;
	out = incoming.front();
	incoming.pop();
	return true;
}
#include "Client.h"

#include <iostream>

void Client::connect()
{
	if (socket == nullptr)
	{
		socket = std::make_unique<sf::TcpSocket>();
	}
	if (socket->connect(*sf::IpAddress::fromString("127.0.0.1"), 53000) == sf::Socket::Status::Done)
	{
		std::cout << "You're connected!\n";;
		connected = true;
	}
	else
	{
		std::cout << "Failed top connect to 127.0.0.1::53000\n";
	}
}

void Client::input() 
{
	while (running)
	{
		std::string str;
		std::getline(std::cin, str);
		std::cin.clear();

		if (connected)
		{
			socket->send(reinterpret_cast<char*>(str.data()), str.length());
		}
	}
}


void Client::run()
{
	running = true;
	std::thread input_thread([this] { input(); });
	input_thread.detach();

	char buffer[1028];
	while (running && connected)
	{
		std::size_t received = 0;
		sf::Socket::Status status = socket->receive(buffer, sizeof(buffer) - 1, received);

		if (status != sf::Socket::Status::Done)
		{
			connected = false;
			running = false;
			std::cout << "Disconnected from server\n";
			socket->disconnect();
			break;
		}

		buffer[received] = '\0';
		std::cout << buffer << std::endl;
	}
}

//keep just incase
//void Client::run()
//{
//	running = true;
//	std::thread input_thread([&] {input(); });
//	input_thread.detach();
//
//	while (running)
//	{
//		char static_buffer[1828];
//		while (connected)
//		{
//			std::size_t received;
//			sf::Socket::Status status = socket->receive(static_buffer, 1028, received);
//
//			if (status == sf::Socket::Status::Disconnected)
//			{
//				connected = false;
//				std::cout << "Clean disconnection \n";
//				socket->disconnect();
//				break;
//			}
//			else
//			{
//				if (received < 1028) static_buffer[received] = '\0';
//				std::cout << static_buffer << std::endl;
//			}
//		}
//	}
//}
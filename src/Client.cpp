#include "Client.h"

void Client::connect()
{
	if (socket == nullptr)
	{
		socket = std::make_unique<sf::TcpSocket>();
	}

	if (socket->connect(*sf::IpAddress::fromString("127.0.0.1"), 53000) == sf::Socket::Status::Done)
	{
		std::cout << "Connected to server" << std::endl;
		connected = true;
	}
	else
	{
		std::cout << "Error: Could not connect to server: 127.0.0.1:53000" << std::endl;
	}
}
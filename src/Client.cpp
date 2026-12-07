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

void Client::input()
{
	while (running)
	{
		std::string str;
		std::getline(std::cin, str);
		std::cin.clear();

		if (connected)
		{
			socket->send(reinterpret_cast<const void*>(str.data()), str.length());
		}
	}
}

void Client::run()
{
	running = true;
	std::thread inputThread([&] {input(); });
	inputThread.detach();

	while (running)
	{
		char staticBuffer[1028];
		while (connected)
		{
			std::size_t received;
			sf::Socket::Status status = socket->receive(staticBuffer, 1028, received);

			if (status ==  sf::Socket::Status::Disconnected)
			{
				std::cout << "Disconnected from server" << std::endl;
				connected = false;
				socket->disconnect();
				break;
			}
			else
			{
				if (received < 1028) staticBuffer[received] = '\0';
				std::cout << "Received: " << staticBuffer << std::endl;
			}
		}
	}
}
#include "Server.h"




void Server::init()
{
	if (listen == nullptr)
	{
		listener = std::make_unique<sf::TcpListener>();
	}

	if (listener->listen(53000) != sf::Socket::Status::Done)
	{
		std::cout << "Error: Could not bind listener on port 53000" << std::endl;
	}
}
void Server::run()
{
	while (running)
	{
		sf::TcpSocket& c_sock = *connections.emplace_back(std::make_unique<sf::TcpSocket>());

		if (listener->accept(c_sock) != sf::Socket::Status::Done)
		{
			connections.pop_back();
			std::cout << "Error: Could not accept connection on server side" << std::endl;
			continue;
		}

		std::cout << "New connection accepted @" << c_sock.getRemotePort() << std::endl;
	}
}
void Server::listen(sf::TcpSocket& c_socket)
{

}
void Server::send(std::string& message, sf::TcpSocket& c_socket)
{

}
void Server::input()
{

}
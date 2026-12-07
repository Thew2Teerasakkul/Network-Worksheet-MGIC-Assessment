
#include "Game.h"
#include "Tile.h"
#include <iostream>


Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
  
}

Game::~Game()
{
    
}

bool Game::init()
{
    board = std::make_shared<Board>(window);
    board->init();   

	gameState = MENU;

	hostOption.setString("Host Game");
	hostOption.setCharacterSize(70);
	hostOption.setFillColor(sf::Color::White);
	hostOption.setPosition({900, 300});

	joinOption.setString("Join Game");
	joinOption.setCharacterSize(70);
	joinOption.setFillColor(sf::Color::White);
	joinOption.setPosition({900, 500});

    return true;
}

void Game::update(float dt)
{

}

void Game::render()
{
	if (gameState == MENU) 
	{
		board->render();
		window.draw(hostOption);
		window.draw(joinOption);
	}
}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
    board->mouseButtonPressed(event);

	if (gameState == MENU)
	{
		if (hostOption.getGlobalBounds().contains(sf::Vector2f(event->position)))
		{
			gameState = GAME;
			std::cout << "Creating Server" << std::endl;
			server = std::make_unique<Server>();
			server->init();
			server->run();
		}
		else if (joinOption.getGlobalBounds().contains(sf::Vector2f(event->position)))
		{
			gameState = GAME;
			std::cout << "Attempting to join a server" << std::endl;
			client = std::make_unique<Client>();
			client->connect();
			client->run();
		}
	}
}

void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
    board->mouseButtonReleased(event);    
}

void Game::keyPressed(const sf::Event::KeyPressed* event)
{

}

void Game::keyReleased(const sf::Event::KeyReleased* event)
{

}

void Game::mouseMoved(const sf::Event::MouseMoved* event)
{
    board->mouseMoved(event);
}





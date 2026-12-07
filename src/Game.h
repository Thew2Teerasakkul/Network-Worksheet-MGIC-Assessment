
#pragma once

#include <SFML/Graphics.hpp>
#include "Board.h"
#include "Server.h"
#include "Client.h"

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
	std::shared_ptr<Server> server;
	std::shared_ptr<Client> client;

	sf::Font font{ "../Data/Fonts/OpenSans-Bold.ttf" };
	sf::Text hostOption = sf::Text(font);
	sf::Text joinOption = sf::Text(font);

	enum GameState{ MENU, GAME };
	GameState gameState;
};


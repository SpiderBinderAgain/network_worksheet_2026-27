
#pragma once

#include <SFML/Graphics.hpp>
#include "Game/Board.h"
#include "Network/Client.h"
#include "Network/Server.h"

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

	std::unique_ptr<Server> m_server;
	std::unique_ptr<Client> m_client;
	std::thread m_thread_network;

	sf::Font m_default_font;
	std::unique_ptr<sf::Text> m_menu_text;
	sf::RectangleShape m_server_button;
	sf::RectangleShape m_client_button;

	enum Gamestate
	{
		STARTUP,
		GAMEPLAY
	} m_gamestate = STARTUP;
};
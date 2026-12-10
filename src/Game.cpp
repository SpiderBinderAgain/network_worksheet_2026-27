
#include "Game.h"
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
    bool success = true;

    // Load default game font from file
    if (!m_default_font.openFromFile("../Data/Fonts/OpenSans-Bold.ttf"))
    {
        std::cout << "Error: Font failed to load" << std::endl;
        success = false;
    }
    // Set hardcoded menu text properties
    m_menu_text = std::make_unique<sf::Text>(m_default_font);
    m_menu_text->setString("Host Server\nJoin Server");
    m_menu_text->setCharacterSize(72);
    m_menu_text->setPosition({860.f, 90.f});
    m_menu_text->setStyle(sf::Text::Bold);

    m_server_button = sf::RectangleShape({450.f, 70.f});
    m_server_button.setPosition({850.f, 100.f});
    m_server_button.setFillColor(sf::Color(0, 0, 0, 0));
    m_server_button.setOutlineColor(sf::Color::Magenta);
    m_server_button.setOutlineThickness(4.f);

    m_client_button = sf::RectangleShape({450.f, 70.f});
    m_client_button.setPosition({850.f, 200.f});
    m_client_button.setFillColor(sf::Color(0, 0, 0, 0));
    m_client_button.setOutlineColor(sf::Color::Blue);
    m_client_button.setOutlineThickness(4.f);

    board = std::make_shared<Board>(window);
    board->init();

    return true;
}

void Game::update(float dt)
{
    // NOTE: Remove after testing is done
    //std::cout << sf::Mouse::getPosition(window).x << " - " << sf::Mouse::getPosition(window).y << std::endl;
}

void Game::render()
{
    if (m_gamestate == Gamestate::STARTUP)
    {
        window.draw(*m_menu_text);
        window.draw(m_server_button);
        window.draw(m_client_button);
    }

    board->render();    
}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
    // Get cursor position as a Vector2f
    sf::Vector2f cursor_position = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));

    // Check gamestate for mouse input handling
    switch (m_gamestate)
    {
    case STARTUP:
        // Check for button press and set next mode if needed
        if (m_server_button.getGlobalBounds().contains(cursor_position))
        {
            m_gamestate = Gamestate::GAMEPLAY;

            std::cout << "Console: Creating Server" << std::endl;

            m_server = std::make_unique<Server>();
            m_server->init();
            m_thread_network = std::thread([&] { m_server->run(); });
        }
        else if (m_client_button.getGlobalBounds().contains(cursor_position))
        {
            m_gamestate = Gamestate::GAMEPLAY;

            std::cout << "Console: Attempting to connect to server" << std::endl;

            m_client = std::make_unique<Client>();
            m_client->connect();
            m_thread_network = std::thread([&] { m_client->run(); });
        }
        break;

    case GAMEPLAY:
        board->mouseButtonPressed(event);
        break;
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





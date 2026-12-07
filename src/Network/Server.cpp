
#include "Server.h"


void Server::init()
{
    if (m_listener == nullptr)
    {
        m_listener = std::make_unique<sf::TcpListener>();
    }

    if (m_listener->listen(53000) != sf::Socket::Status::Done)
    {
        std::cout << "Error: Failed to bind listener to port 53000" << std::endl;
    }
}

void Server::run()
{
    while (m_is_running)
    {
        sf::TcpSocket& c_socket = *m_connections.emplace_back(std::make_unique<sf::TcpSocket>());

        if (m_listener->accept(c_socket) != sf::Socket::Status::Done)
        {
            m_connections.pop_back();
            std::cout << "Error: Connection failed on server side" << std::endl;
            continue;
        }

        std::cout << "Console: Client connected @ " << c_socket.getRemotePort() << std::endl;
    }
}
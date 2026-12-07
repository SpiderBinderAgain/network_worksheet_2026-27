
#include "Client.h"


void Client::connect()
{
    if (m_socket == nullptr)
    {
        m_socket = std::make_unique<sf::TcpSocket>();
    }

    std::string temp_address = "127.0.0.1";
    if (m_socket->connect(*sf::IpAddress::fromString(temp_address), 53000) == sf::Socket::Status::Done)
    {
        std::cout << "Console: You're connected!" << std::endl;
        m_is_connected = true;
    }
    else
    {
        std::cout << "Console: Failed to connect to " << temp_address << std::endl;
    }
}
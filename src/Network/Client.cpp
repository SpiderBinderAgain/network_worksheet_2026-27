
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

void Client::input()
{
    while (m_is_running)
    {
        // Get input string from console
        // std::getline will hold execution till an input
        std::string str;
        std::getline(std::cin, str);
        std::cin.clear();

        // Check for connection to server then send input as char*
        if (m_is_connected)
        {
            m_socket->send(reinterpret_cast<char*>(str.data()), str.length());
        }
    }
}

void Client::run()
{
    m_is_running = true;
    // Make seperate thread to await user input
    std::thread input_thread([&] { input(); }); // NOTE: Lambda function here may be able to be replaced by Client::input
    input_thread.detach();

    while (m_is_running)
    {
        char static_buffer[1028];
        while (m_is_connected)
        {
            // Wait for message from server
            std::size_t recieved;
            sf::Socket::Status status = m_socket->receive(static_buffer, 1028, recieved);

            // Check for disconnection status
            if (status == sf::Socket::Status::Disconnected)
            {
                // Disconnect socket if connection is disconnected
                m_is_connected = false;
                std::cout << "Client: Clean disconnection" << std::endl;
                m_socket->disconnect();
            }
            else
            {
                // Output recieved string to console window
                if (recieved < 1028) { static_buffer[recieved] = '\0'; }
                std::cout << "[Server]: " << static_buffer << std::endl;
            }
        }
    }
}
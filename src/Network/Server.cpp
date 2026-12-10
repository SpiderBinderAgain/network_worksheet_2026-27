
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
    // Make seperate thread to await input from user
    std::thread input_thread([&] { input(); });
    input_thread.detach();

    while (m_is_running)
    {
        // Make a new sf::TcpSocket in m_connections
        sf::TcpSocket& c_socket = *m_connections.emplace_back(std::make_unique<sf::TcpSocket>());

        // Await connection from client
        if (m_listener->accept(c_socket) != sf::Socket::Status::Done)
        {
            // Remove socket if connection fails and restart loop
            m_connections.pop_back();
            std::cout << "Error: Connection failed on server side" << std::endl;
            continue;
        }

        std::cout << "Console: Client connected @ " << c_socket.getRemotePort() << std::endl;

        // On successful socket connection, make a new thread to await client messages
        m_workers.emplace_back([&] {
            listen(c_socket); // Listen function only exits on a socket disconnect
            std::cout << "Server: Disconnect detected" << std::endl;
            std::lock_guard<std::mutex> lock(m_mutex);

            // Search m_connections for matching socket and remove from vector
            for (int i = 0; i < m_connections.size(); i++)
            {
                if (m_connections[i]->getRemotePort() == c_socket.getRemotePort())
                {
                    m_connections.erase(std::next(m_connections.begin(), i));
                    break;
                }
            }
        });
    }
}


void Server::listen(sf::TcpSocket& c_socket)
{
    // Remain checking socket for messages while socket is valid
    bool continue_recieving = true;

    char data[1028];
    std::size_t recieved;

    while (continue_recieving)
    {
        sf::Socket::Status status = c_socket.receive(data, 1028, recieved);

        if (status == sf::Socket::Status::Disconnected)
        {
            continue_recieving = false;
            std::cout << "Server: Client disconnected";
        }

        if (recieved < 1028) { data[recieved] = '\0'; }
        relay(data, c_socket);

        std::cout << "[Client]: " << reinterpret_cast<char*>(data) << std::endl;
    }

    c_socket.disconnect();
}

void Server::relay(std::string buffer, sf::TcpSocket& c_socket)
{
    char* message = reinterpret_cast<char*>(buffer.data());

    std::lock_guard<std::mutex> lock(m_mutex);

    for (std::unique_ptr<sf::TcpSocket>& connection : m_connections)
    {
        if (connection->getRemotePort() != c_socket.getRemotePort())
        {
            connection->send(message, buffer.size());
        }
    }
}


void Server::input()
{
    while (m_is_running)
    {
        // Get input string from console
        // std::getline will hold execution till an input
        std::string str;
        std::getline(std::cin, str);
        std::cin.clear();

        // Send input to all connected clients
        std::lock_guard<std::mutex> lock(m_mutex);
        for (std::unique_ptr<sf::TcpSocket>& connection : m_connections)
        {
            connection->send(reinterpret_cast<char*>(str.data()), str.length());
        }
    }
}
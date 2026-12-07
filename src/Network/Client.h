
#ifndef NETWORK_CLIENT_H
#define NETWORK_CLIENT_H

#include <SFML/Network.hpp>
#include <atomic>
#include <iostream>
#include <thread>

class Client
{
public:
    void connect();
    void input();
    void run();
    std::atomic<bool> m_is_running = false;
    std::atomic<bool> m_is_connected = false;

private:
    std::unique_ptr<sf::TcpSocket> m_socket;

};

#endif // NETWORK_CLIENT_H
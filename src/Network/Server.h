
#ifndef NETWORK_SERVER_H
#define NETWORK_SERVER_H

#include <SFML/Network.hpp>
#include <iostream>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

class Server
{
public:
    void init();
    void run();
    void listen(sf::TcpSocket& c_socket);
    void relay(std::string buffer, sf::TcpSocket& c_socket);
    void input();

private:
    std::vector<std::thread> m_workers;
    std::vector<std::unique_ptr<sf::TcpSocket>> m_connections;
    
    std::unique_ptr<sf::TcpListener> m_listener;

    bool m_is_running = true;
    std::mutex m_mutex;

};

#endif // NETWORK_SERVER_H
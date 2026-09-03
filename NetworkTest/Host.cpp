#include <SFML/Network.hpp>
#include <iostream>

int main() {
    sf::TcpListener listener;
    listener.listen(55001);

    sf::TcpSocket client;
    if (listener.accept(client) == sf::Socket::Status::Done) {
        std::cout << "New connection from " << client.getRemoteAddress().value() << "\n";
        sf::Packet packet;
        packet << std::string("Hello");
        client.send(packet);
    }
    return 0;
}
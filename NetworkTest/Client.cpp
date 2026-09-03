#include <SFML/Network.hpp>
#include <iostream>

int main() {
    sf::TcpSocket socket;
    if (socket.connect(sf::IpAddress::LocalHost, 55001) != sf::Socket::Status::Done) {
        std::cout << "Connection failed\n";
        return 1;
    }

    sf::Packet packet;
    if (socket.receive(packet) == sf::Socket::Status::Done) {
        std::string message;
        packet >> message;
        std::cout << "Received: " << message << "\n";
    }
    return 0;
}
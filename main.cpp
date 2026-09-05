#include "game.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: app.exe [host|client]\n";
        return 1;
    }

    std::string role = argv[1];
    if (role == "client" && argc < 3) {
        std::cout << "Usage: app.exe client <ip>\n";
    }
    
    Game game;

    if (role == "host") {
        game.runAsHost();
    }
    else if (role == "client") {
        game.givenIp = argv[2];
        game.runAsClient();
    }
    else {
        std::cout << "Unknown role: " << role << "\n";
        return 1;
    }
    return 0;
}
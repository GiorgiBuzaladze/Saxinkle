#include "greeter.h"

std::string name;

void askName() {
	std::cout << "Enter your Name: ";
	std::cin >> name;
}
std::string makeGreeting(const std::string& name) {
	return "Hello, " + name + '!';
}
#include "greeter.h"


int main() {
	askName();
	std::cout << makeGreeting(name) << std::endl;
	std::this_thread::sleep_for(std::chrono::seconds(5));
}
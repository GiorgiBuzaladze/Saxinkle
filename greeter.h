#pragma once
#include <string>
#include <iostream>
#include <thread>
#include <chrono>

void askName();
std::string makeGreeting(const std::string& name);
extern std::string name;
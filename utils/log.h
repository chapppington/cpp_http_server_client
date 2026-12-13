#pragma once
#include <iostream>

template<typename T>
static void Log(T message) {
    std::cout << message << std::endl;
}
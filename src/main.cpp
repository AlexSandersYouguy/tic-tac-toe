#include "app/application.hpp"

#include <exception>
#include <iostream>

int main() {
    try {
        return ttt::app::Application{}.run();
    } catch (const std::exception &error) {
        std::cerr << "Tic Tac Toe: " << error.what() << '\n';
        return 1;
    }
}

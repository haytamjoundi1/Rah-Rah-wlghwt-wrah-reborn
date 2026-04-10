#include <iostream>
#include <stdexcept>
#include "../include/Game.hpp"

/**
 * @file  main.cpp
 * @brief Entry point for BunkerRun.
 *
 * Creates the Game object and starts the main loop.
 * All exceptions are caught here and printed to stderr.
 */
int main() {
    try {
        Game game;
        game.run();
    }
    catch (const std::exception& e) {
        std::cerr << "[FATAL] " << e.what() << '\n';
        return EXIT_FAILURE;
    }
    catch (...) {
        std::cerr << "[FATAL] Unknown exception.\n";
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

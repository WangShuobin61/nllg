#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include "Renderer.h"
#include "Tetromino.h"

constexpr int GRID_WIDTH = 10;
constexpr int GRID_HEIGHT = 20;
constexpr int CELL_SIZE = 40;

class Game {
    sf::RenderWindow window;
    std::vector<std::vector<int>> gameGrid;
    Renderer renderer;
    std::unique_ptr<Tetromino> currentTetromino;

public:
    void initialize();
    void run();
    
private:
    void handleEvents();
    void update();
    void render();
};
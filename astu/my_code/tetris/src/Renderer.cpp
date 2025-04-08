#include "../include/Renderer.h"
#include <SFML/Graphics.hpp>

void Renderer::loadResources() {
    font.loadFromFile("../resources/fonts/arial.ttf");
    blockTexture.loadFromFile("../resources/textures/blocks.png");
    
    blockColors = {
        sf::Color::Cyan,    // I型
        sf::Color::Yellow, // O型
        sf::Color(128,0,128), // T型
        sf::Color::Green,  // S型
        sf::Color::Red,    // Z型
        sf::Color::Blue,   // J型
        sf::Color(255,165,0) // L型
    };
}

void Renderer::drawGameGrid(sf::RenderWindow& window, const std::vector<std::vector<int>>& grid) {
    sf::RectangleShape cell(sf::Vector2f(CELL_SIZE-1, CELL_SIZE-1));
    
    for(int x = 0; x < GRID_WIDTH; ++x) {
        for(int y = 0; y < GRID_HEIGHT; ++y) {
            if(grid[x][y]) {
                cell.setPosition(x*CELL_SIZE, y*CELL_SIZE);
                cell.setFillColor(blockColors[grid[x][y] - 1]);
                window.draw(cell);
            }
        }
    }
}

void Renderer::drawTetromino(sf::RenderWindow& window, const Tetromino& tetromino) {
    sf::RectangleShape block(sf::Vector2f(CELL_SIZE-1, CELL_SIZE-1));
    auto shape = tetromino.getCurrentShape();
    auto pos = tetromino.getPosition();
    
    for(int y = 0; y < shape.size(); ++y) {
        for(int x = 0; x < shape[y].size(); ++x) {
            if(shape[y][x]) {
                block.setFillColor(blockColors[static_cast<int>(tetromino.type)]);
                block.setPosition((pos.x + x)*CELL_SIZE, (pos.y + y)*CELL_SIZE);
                window.draw(block);
            }
        }
    }
}

void Renderer::drawUI(sf::RenderWindow& window, int score) {
    scoreText.setFont(font);
    scoreText.setString("Score: " + std::to_string(score));
    scoreText.setCharacterSize(24);
    scoreText.setPosition(GRID_WIDTH*CELL_SIZE + 20, 20);
    window.draw(scoreText);
}
#pragma once
#include <array>
#include <SFML/Graphics.hpp>
#include "Game.h"
#include "Tetromino.h"

class Renderer {
    sf::Font font;
    sf::Text scoreText;
    sf::Texture blockTexture;
    std::array<sf::Color, 8> blockColors;

public:
    void loadResources();
    void drawGameGrid(sf::RenderWindow& window, const std::vector<std::vector<int>>& grid);
    void drawTetromino(sf::RenderWindow& window, const Tetromino& tetromino);
    void drawUI(sf::RenderWindow& window, int score);
};
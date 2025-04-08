#pragma once
#include <vector>
#include <SFML/Graphics.hpp>

enum class TetrominoType { I, O, T, S, Z, J, L };

class Tetromino {
public:
    TetrominoType type;
    int rotationState;
    sf::Vector2i position;
    std::vector<std::vector<int>> shapeData;

public:
    Tetromino(TetrominoType type, sf::Vector2i startPos);
    
    void rotate(bool clockwise);
    bool checkCollision(const std::vector<std::vector<int>>& grid) const;
    std::vector<std::vector<int>> getCurrentShape() const;
    sf::Vector2i getPosition() const { return position; }
    void move(sf::Vector2i direction) { position += direction; }
};
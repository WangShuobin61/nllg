#include "../include/Tetromino.h"
#include "../include/Game.h"

Tetromino::Tetromino(TetrominoType type, sf::Vector2i startPos) 
    : type(type), position(startPos), rotationState(0) {
    // 初始化各类型方块的形状数据
    switch(type) {
        case TetrominoType::I:
            shapeData = {{1,1,1,1}}; break;
        case TetrominoType::O:
            shapeData = {{1,1},{1,1}}; break;
        case TetrominoType::T:
            shapeData = {{0,1,0},{1,1,1}}; break;
        case TetrominoType::S:
            shapeData = {{0,1,1},{1,1,0}}; break;
        case TetrominoType::Z:
            shapeData = {{1,1,0},{0,1,1}}; break;
        case TetrominoType::J:
            shapeData = {{1,0,0},{1,1,1}}; break;
        case TetrominoType::L:
            shapeData = {{0,0,1},{1,1,1}}; break;
    }
}

void Tetromino::rotate(bool clockwise) {
    // 矩阵旋转算法
    std::vector<std::vector<int>> newShape(shapeData[0].size(), 
        std::vector<int>(shapeData.size()));
    
    for(size_t i = 0; i < shapeData.size(); ++i)
        for(size_t j = 0; j < shapeData[0].size(); ++j)
            newShape[j][shapeData.size()-1-i] = shapeData[i][j];

    shapeData = clockwise ? newShape : 
        std::vector<std::vector<int>>(newShape.rbegin(), newShape.rend());
}

bool Tetromino::checkCollision(const std::vector<std::vector<int>>& grid) const {
    // 边界和已有方块的碰撞检测
    for(int y = 0; y < shapeData.size(); ++y) {
        for(int x = 0; x < shapeData[y].size(); ++x) {
            if(shapeData[y][x]) {
                int worldX = position.x + x;
                int worldY = position.y + y;
                
                if(worldX < 0 || worldX >= GRID_WIDTH || 
                   worldY >= GRID_HEIGHT || 
                   (worldY >=0 && grid[worldX][worldY]))
                    return true;
            }
        }
    }
    return false;
}

std::vector<std::vector<int>> Tetromino::getCurrentShape() const {
    return shapeData;
}
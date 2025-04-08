#include "../include/Game.h"

void Game::initialize() {
    // 初始化游戏窗口（尺寸根据后续资源调整）
    window.create(sf::VideoMode(800, 1000), "俄罗斯方块");
    
    // 初始化随机数生成器
    srand(time(nullptr));
    
    // 初始化游戏区域（10x20网格）
    gameGrid.resize(GRID_WIDTH, std::vector<int>(GRID_HEIGHT, 0));
}

void Game::run() {
    while (window.isOpen()) {
        handleEvents();
        update();
        render();
    }
}

void Game::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            window.close();
    }
}

void Game::update() {
    // 游戏状态更新逻辑
}

void Game::render() {
    window.clear(sf::Color::Black);
    
    // 绘制游戏网格
    renderer.drawGameGrid(window, gameGrid);
    
    // 绘制当前方块
    if(currentTetromino) {
        renderer.drawTetromino(window, *currentTetromino);
    }
    
    window.display();
}
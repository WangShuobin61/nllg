#include "../include/Game.h"
#include "../include/Renderer.h"
#include <SFML/Audio.hpp>

int main() {
    Game game;
    Renderer renderer;
    
    game.initialize();
    renderer.loadResources();
    
    // 加载背景音乐
    sf::Music bgMusic;
    bgMusic.openFromFile("../resources/audio/theme.ogg");
    bgMusic.setLoop(true);
    bgMusic.play();
    
    game.run();
    return 0;
}
#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
#include <algorithm>


using namespace sf;
const int W = 400;
const int H = 600;
const int PLAYER_SIZE = 20;
const int PLATFORM_WIDTH = 80;
const int PLATFORM_HEIGHT = 15;
const float GRAVITY = 0.3f;
const float JUMP = -12.0f;
const float MOVE_SPEED = 5.0;

struct Platform{
    float x, y;
    Platform(float posX, float posY) : x(posX), y(posY) {}
};

class DoodleGame{

public:
    DoodleGame() : window(VideoMode({W,H}), "DoodleGame"),
                    playerX(W/2 - PLAYER_SIZE/2),
                    playerY(H - 100),
                    velocityX(0), velocityY(0), cameraY(0), score(0), gameOver(0),
                    rng(std::random_device{}()){
                        window.setFramerateLimit(60);
                        platforms.emplace_back(W/2 - PLATFORM_WIDTH/2, H - 50);
                        for(int i = 0; i < 25; i++){
                            platforms.emplace_back(10 + (rng() % (W - PLATFORM_WIDTH - 20)), H - 25 - (i+1) * 100);
                        }
                    }
    
    void update(){
        if(gameOver) return;

        velocityX = 0;
        if(Keyboard::isKeyPressed(Keyboard::Key::Left)) velocityX = -MOVE_SPEED;
        if(Keyboard::isKeyPressed(Keyboard::Key::Right)) velocityX = MOVE_SPEED;

        velocityY += GRAVITY;
        playerX += velocityX;
        playerY += velocityY;

        if(playerX < -PLAYER_SIZE) playerX = W;
        if(playerX > W) playerX = -PLAYER_SIZE;

        if(velocityY > 0){
            for(auto& platform : platforms){
                if(playerX + PLAYER_SIZE > platform.x && playerX < platform.x + PLATFORM_WIDTH && 
                    playerY + PLAYER_SIZE > platform.y && playerY < platform.y + PLATFORM_HEIGHT){
                        playerY = platform.y - PLAYER_SIZE;
                        velocityY = JUMP;
                        break;
                }
            }
        }

        if(playerY < cameraY + H * 0.3f){
            cameraY = playerY - H * 0.3f;
            score = std::max(score, (int)(-cameraY / 10));
        }

        while(platforms.back().y > cameraY - H){
            float y = platforms.back().y - (80 + rng() % 40);
            platforms.emplace_back(10 + (rng() % (W - PLATFORM_WIDTH - 20)), y);
        }

        platforms.erase(std::remove_if(platforms.begin(), platforms.end(), [this](const Platform& platform){
            return platform.y > cameraY + H + 100;
        }), platforms.end());

        if(playerY > H + 200) gameOver = true;
    }

    void drawNumber(int number, float x, float y, Color color){
        std::string numStr = std::to_string(number);
        float digitWidth = 12; 
        float digitSpacing = 16;
        
        for(size_t i = 0; i < numStr.length(); i++){
            int digit = numStr[i] - '0';
            float digitX = x + i * digitSpacing;

            if(digit == 0 || digit == 2 || digit == 3 || digit == 5 || digit == 7 || digit == 8 || digit == 9){
                RectangleShape top(Vector2f(digitWidth, 2));
                top.setPosition(Vector2f(digitX, y));
                top.setFillColor(color);
                window.draw(top);
            }
            if(digit == 0 || digit == 4 || digit == 5 || digit == 6 || digit == 8 || digit == 9){
                RectangleShape topLeft(Vector2f(2, 6));
                topLeft.setPosition(Vector2f(digitX, y));
                topLeft.setFillColor(color);
                window.draw(topLeft);
            }
            if(digit == 0 || digit == 1 || digit == 2 || digit == 3 || digit == 4 || digit == 7 || digit == 8 || digit == 9){
                RectangleShape topRight(Vector2f(2, 6));
                topRight.setPosition(Vector2f(digitX + digitWidth - 2, y));
                topRight.setFillColor(color);
                window.draw(topRight);
            }
            if(digit == 2 || digit == 3 || digit == 4 || digit == 5|| digit == 6 || digit == 8 || digit == 9){
                RectangleShape middle(Vector2f(digitWidth, 2));
                middle.setPosition(Vector2f(digitX, y + 6));
                middle.setFillColor(color);
                window.draw(middle);
            }
            if(digit == 0 || digit == 2 || digit == 6 || digit == 8 ){
                RectangleShape bottomLeft(Vector2f(2, 6));
                bottomLeft.setPosition(Vector2f(digitX, y + 8));
                bottomLeft.setFillColor(color);
                window.draw(bottomLeft);
            }
            if(digit == 0 || digit == 1 || digit == 3 || digit == 4 || digit == 5 || digit == 6 || digit == 8 || digit == 9 ){
                RectangleShape bottomRight(Vector2f(2, 6));
                bottomRight.setPosition(Vector2f(digitX + digitWidth - 2, y + 8));
                bottomRight.setFillColor(color);
                window.draw(bottomRight);
            }
            if(digit == 0 || digit == 2 || digit == 3 ||  digit == 5 || digit == 6 || digit == 8 || digit == 9 ){
                RectangleShape bottom(Vector2f(digitWidth, 2));
                bottom.setPosition(Vector2f(digitX, y + 14));
                bottom.setFillColor(color);
                window.draw(bottom);
            }
        }
    }

    void draw(){
        window.clear(Color(135, 206, 250));

        RectangleShape platformShape(Vector2f(PLATFORM_WIDTH, PLATFORM_HEIGHT));
        platformShape.setFillColor(Color::Black);
        for(auto& platform : platforms){
            float screenY = platform.y - cameraY;
            if(screenY > -PLATFORM_HEIGHT && screenY < H + PLATFORM_HEIGHT){
                platformShape.setPosition(Vector2f(platform.x, screenY));
                window.draw(platformShape);
            }
        }

        RectangleShape playerShape(Vector2f(PLAYER_SIZE, PLAYER_SIZE));
        playerShape.setFillColor(Color::Red);
        playerShape.setPosition(Vector2f(playerX, playerY - cameraY));
        window.draw(playerShape);

        drawNumber(score, 10, 10, Color::Yellow);

        int currentHeight = (int)(-cameraY);
        drawNumber(currentHeight, 10, 30, Color::Cyan);

        if(gameOver){
            RectangleShape overlay(Vector2f(W, H));
            overlay.setFillColor(Color(0,0,0,128));
            window.draw(overlay);

            RectangleShape x1(Vector2f(80, 6));
            x1.setPosition(Vector2f(W/2 - 40, H/2));
            x1.setRotation(degrees(45));
            x1.setFillColor(Color(Color::Red));
            window.draw(x1);

            RectangleShape x2(Vector2f(80, 6));
            x2.setPosition(Vector2f(W/2 - 40, H/2));
            x2.setRotation(degrees(-45));
            x2.setFillColor(Color(Color::Red));
            window.draw(x2);
        }

        window.display();

    }

    void run(){
        while(window.isOpen()){
            while(const std::optional event = window.pollEvent()){
                if(event->is<Event::Closed>()) window.close();
                if(const auto* keyPress = event->getIf<Event::KeyPressed>()){
                    if(gameOver && keyPress->code == Keyboard::Key::R){
                        playerX = W/2 - PLAYER_SIZE/2;
                        playerY = H - 100;
                        velocityX = velocityY = cameraY = 0;
                        score = 0;
                        gameOver = false;
                        platforms.clear();
                        platforms.emplace_back(W/2 - PLATFORM_WIDTH/2, H - 50);
                        for(int i = 0; i < 25; i++){
                            platforms.emplace_back(10 + (rng() % (W - PLATFORM_WIDTH - 20)), H - 50 - (i+1) * 100);
                        }
                    }
                }
            }
            update();
            draw();
        }
    }


private:
    RenderWindow window;
    std::vector<Platform> platforms;
    float playerX, playerY, velocityX, velocityY, cameraY;
    int score;
    bool gameOver;
    std::mt19937 rng;

};


int main(){

    DoodleGame().run();
    return 0;
}
#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <vector>

using namespace std;

// ============= ENCAPSULATION =============
class GameData {
private:
    int lanePos[3];
    int playerLane;
    int obstacleLane;
    int obstacleY;
    int score;
    bool gameOver;
    
    // Gun system variables
    int ammo;
    int bullets[3][2];  // Store bullet positions [x][y]
    int bulletCount;
    int rechargeCounter;
    
public:
    GameData() {
        lanePos[0] = 5; lanePos[1] = 15; lanePos[2] = 25;
        playerLane = 1;
        obstacleLane = 0;
        obstacleY = 0;
        score = 0;
        gameOver = false;
        
        // Gun initialization
        ammo = 3;
        bulletCount = 0;
        rechargeCounter = 0;
        for(int i = 0; i < 3; i++) {
            bullets[i][0] = -1;
            bullets[i][1] = -1;
        }
    }
    
    // Getters and Setters (ENCAPSULATION)
    int* getLanePos() { return lanePos; }
    int getPlayerLane() { return playerLane; }
    void setPlayerLane(int lane) { playerLane = lane; }
    int getObstacleLane() { return obstacleLane; }
    void setObstacleLane(int lane) { obstacleLane = lane; }
    int getObstacleY() { return obstacleY; }
    void setObstacleY(int y) { obstacleY = y; }
    int getScore() { return score; }
    void setScore(int s) { score = s; }
    bool isGameOver() { return gameOver; }
    void setGameOver(bool over) { gameOver = over; }
    
    // Gun methods
    int getAmmo() { return ammo; }
    void shoot(int carX, int carY) {
        if(ammo > 0 && bulletCount < 3) {
            bullets[bulletCount][0] = carX;
            bullets[bulletCount][1] = carY - 1;
            bulletCount++;
            ammo--;
        }
    }
    
    void updateBullets() {
        for(int i = 0; i < bulletCount; i++) {
            bullets[i][1]--; // Move bullet up
            
            // Check collision with obstacle
            if(bullets[i][0] == lanePos[obstacleLane] && bullets[i][1] == obstacleY) {
                // Destroy obstacle and bullet
                bullets[i][0] = -1;
                obstacleY = 0;
                obstacleLane = rand() % 3;
                score++;
                // Remove bullet by shifting
                for(int j = i; j < bulletCount - 1; j++) {
                    bullets[j][0] = bullets[j+1][0];
                    bullets[j][1] = bullets[j+1][1];
                }
                bulletCount--;
                i--;
            }
            // Remove bullets that went off screen
            else if(bullets[i][1] < 0) {
                for(int j = i; j < bulletCount - 1; j++) {
                    bullets[j][0] = bullets[j+1][0];
                    bullets[j][1] = bullets[j+1][1];
                }
                bulletCount--;
                i--;
            }
        }
    }
    
    void rechargeGun() {
        rechargeCounter++;
        if(rechargeCounter >= 2) { // Recharge after crossing 2 opponents
            ammo = 3;
            rechargeCounter = 0;
        }
    }
    
    bool isBulletAt(int x, int y) {
        for(int i = 0; i < bulletCount; i++) {
            if(bullets[i][0] == x && bullets[i][1] == y)
                return true;
        }
        return false;
    }
};

// ============= INHERITANCE & POLYMORPHISM =============
class GameScreen {
public:
    virtual void display(GameData& data) = 0; // Pure virtual (ABSTRACTION)
    virtual ~GameScreen() {}
};

class RoadDisplay : public GameScreen {
private:
    void drawBorder(int width) {
        for(int i = 0; i < width; i++) cout << "=";
        cout << endl;
    }
    
public:
    void display(GameData& data) override { // POLYMORPHISM
        system("cls");
        int* lanePos = data.getLanePos();
        
        // Top border
        drawBorder(30);
        
        // Road with lanes
        for(int i = 0; i < 10; i++) {
            for(int j = 0; j < 30; j++) {
                bool printed = false;
                
                // Bullet rendering
                if(data.isBulletAt(j, i)) {
                    cout << "*";
                    printed = true;
                }
                // Player car
                else if(j == lanePos[data.getPlayerLane()] && i == 8) {
                    cout << "A";
                    printed = true;
                }
                // Obstacle
                else if(j == lanePos[data.getObstacleLane()] && i == data.getObstacleY()) {
                    cout << "X";
                    printed = true;
                }
                // Lane lines
                else if(j == 10 || j == 20) {
                    cout << "|";
                    printed = true;
                }
                
                if(!printed) cout << " ";
            }
            cout << endl;
        }
        
        // Bottom border
        drawBorder(30);
        
        // Display UI
        cout << "Score: " << data.getScore() << endl;
        cout << "Ammo: " << data.getAmmo() << " | [F] to Shoot" << endl;
    }
};

// ============= GAME CONTROLLER =============
class GameController {
private:
    GameData gameData;
    RoadDisplay roadDisplay;
    
    void moveCar() {
        if((GetAsyncKeyState('A') & 0x8000) && gameData.getPlayerLane() > 0) {
            gameData.setPlayerLane(gameData.getPlayerLane() - 1);
            Sleep(120);
        }
        if((GetAsyncKeyState('D') & 0x8000) && gameData.getPlayerLane() < 2) {
            gameData.setPlayerLane(gameData.getPlayerLane() + 1);
            Sleep(120);
        }
        // Shoot with F key
        if(GetAsyncKeyState('F') & 0x8000) {
            int* lanePos = gameData.getLanePos();
            gameData.shoot(lanePos[gameData.getPlayerLane()], 8);
            Sleep(150);
        }
    }
    
    void generateObstacle() {
        gameData.setObstacleY(gameData.getObstacleY() + 1);
        if(gameData.getObstacleY() > 8) {
            gameData.setObstacleY(0);
            gameData.setObstacleLane(rand() % 3);
            gameData.setScore(gameData.getScore() + 1);
            gameData.rechargeGun(); // Recharge gun when crossing opponent
        }
    }
    
    void checkCollision() {
        if(gameData.getObstacleY() == 8 && gameData.getObstacleLane() == gameData.getPlayerLane()) {
            gameData.setGameOver(true);
        }
    }
    
public:
    void startGame() {
        while(!gameData.isGameOver()) {
            roadDisplay.display(gameData);
            moveCar();
            gameData.updateBullets();
            generateObstacle();
            checkCollision();
            Sleep(200);
        }
    }
    
    int getFinalScore() {
        return gameData.getScore();
    }
};

// ============= MENU SYSTEM (ABSTRACTION) =============
class MenuSystem {
public:
    static void showMenu() {
        while(true) {
            system("cls");
            cout << "==============================" << endl;
            cout << "|     Highway Zombi GAME     |" << endl;
            cout << "|        WITH GUN SYSTEM     |" << endl;
            cout << "==============================" << endl;
            cout << "1. Start Game" << endl;
            cout << "2. Help" << endl;
            cout << "3. Exit" << endl;
            cout << "Enter choice: ";
            
            int choice;
            cin >> choice;
            
            if(choice == 1) {
                GameController game;
                game.startGame();
                
                // Game Over Screen
                system("cls");
                cout << "________ GAME OVER ________" << endl;
                cout << "Final Score: " << game.getFinalScore() << endl;
                cout << "Press ENTER to return to menu..." << endl;
                cin.ignore();
                cin.get();
            }
            else if(choice == 2) {
                system("cls");
                cout << "=========== HELP ===========" << endl;
                cout << "A : Move Left" << endl;
                cout << "D : Move Right" << endl;
                cout << "F : Shoot Gun (*)" << endl;
                cout << endl;
                cout << "Gun System:" << endl;
                cout << "- Start with 3 bullets" << endl;
                cout << "- Recharge after crossing 2 opponents" << endl;
                cout << "- Shooting an enemy destroys it and gives +1 score" << endl;
                cout << endl;
                cout << "Avoid the obstacle cars (X)" << endl;
                cout << "Shoot enemies with * to destroy them" << endl;
                cout << endl;
                cout << "Press ENTER to return..." << endl;
                cin.ignore();
                cin.get();
            }
            else if(choice == 3) {
                exit(0);
            }
            else {
                cout << "Invalid choice!" << endl;
                Sleep(1000);
            }
        }
    }
};

int main() {
    srand((unsigned)time(0));
    MenuSystem::showMenu();
    return 0;
}
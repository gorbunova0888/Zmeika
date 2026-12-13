#include <iostream>
#include <vector>
#include <conio.h>
#include <ctime>
#include <windows.h>

using namespace std;

int main() {
  int WIDTH = 15;
  int HEIGHT = 10;

  vector<int> snakeX = { 5, 4, 3 };
  vector<int> snakeY = { 5, 5, 5 };
  vector<int> obstacleX, obstacleY;

  int dirX = 1, dirY = 0;
  int appleX = 8, appleY = 5;
  int score = 0;
  int moveCount = 0;

  srand(time(0));

  while (true) {
    system("cls");

    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        bool isSnake = false;
        for (int i = 0; i < snakeX.size(); i++) {
          if (snakeX[i] == x && snakeY[i] == y) {
            isSnake = true;
            break;
          }
        }

        bool isObstacle = false;
        for (int i = 0; i < obstacleX.size(); i++) {
           if (obstacleX[i] == x && obstacleY[i] == y) {
             isObstacle = true;
             break;
           }
        }

        if (isSnake) cout << "O ";
        else if (isObstacle) cout << "# ";
        else if (x == appleX && y == appleY) cout << "* ";
        else cout << ". ";
      }
      cout << "\n";
    }
    cout << "Score: " << score << "\n";
    cout << "Moves: " << moveCount << "\n";

    if (_kbhit()) {
      char key = _getch();
      if (key == 'w' && dirY == 0) { dirX = 0; dirY = -1; }
      if (key == 's' && dirY == 0) { dirX = 0; dirY = 1; }
      if (key == 'a' && dirX == 0) { dirX = -1; dirY = 0; }
      if (key == 'd' && dirX == 0) { dirX = 1; dirY = 0; }
    }

    int newHeadX = snakeX[0] + dirX;
    int newHeadY = snakeY[0] + dirY;

    newHeadX = (newHeadX + WIDTH) % WIDTH;
    newHeadY = (newHeadY + HEIGHT) % HEIGHT;

    bool dead = false;
    for (int i = 0; i < snakeX.size() - 1; i++) {
      if (snakeX[i] == newHeadX && snakeY[i] == newHeadY) {
        dead = true;
      }
    }
    for (int i = 0; i < obstacleX.size(); i++) {
      if (obstacleX[i] == newHeadX && obstacleY[i] == newHeadY) {
        dead = true;
      }
    }
    if (dead) {
      cout << "Game Over! Hit yourself or obstacle.\n";
      break;
    }

    snakeX.insert(snakeX.begin(), newHeadX);
    snakeY.insert(snakeY.begin(), newHeadY);

    if (newHeadX == appleX && newHeadY == appleY) {
      score++;

      if (snakeX.size() == WIDTH * HEIGHT) {
        cout << "You win! Final score: " << score << "\n";
        break;
      }

      if (score % 5 == 0) {
        bool placed = false;
        while (!placed) {
          int obsX = rand() % WIDTH;
          int obsY = rand() % HEIGHT;
          bool isFree = true;

          for (int i = 0; i < snakeX.size(); i++) {
            if (snakeX[i] == obsX && snakeY[i] == obsY) isFree = false;
          }
          for (int i = 0; i < obstacleX.size(); i++) {
            if (obstacleX[i] == obsX && obstacleY[i] == obsY) isFree = false;
          }
          if (obsX == appleX && obsY == appleY) isFree = false;

          if (isFree) {
            obstacleX.push_back(obsX);
            obstacleY.push_back(obsY);
            placed = true;
          }
        }
      }

      while (true) {
        appleX = rand() % WIDTH;
        appleY = rand() % HEIGHT;
        bool onSnake = false;
        for (int i = 0; i < snakeX.size(); i++) {
          if (snakeX[i] == appleX && snakeY[i] == appleY) onSnake = true;
        }
        for (int i = 0; i < obstacleX.size(); i++) {
          if (obstacleX[i] == appleX && obstacleY[i] == appleY) onSnake = true;
        }
        if (!onSnake) break;
      }
    } else {
      snakeX.pop_back();
      snakeY.pop_back();
    }

    moveCount++;

    if (moveCount % 10 == 0) {
      int tempWidth = WIDTH;
      WIDTH = HEIGHT;
      HEIGHT = tempWidth;

      for (int i = 0; i < snakeX.size(); i++) {
        int oldX = snakeX[i];
        int oldY = snakeY[i];
        snakeX[i] = HEIGHT - 1 - oldY;
        snakeY[i] = oldX;
      }

      for (int i = 0; i < obstacleX.size(); i++) {
        int oldX = obstacleX[i];
        int oldY = obstacleY[i];
        obstacleX[i] = HEIGHT - 1 - oldY;
        obstacleY[i] = oldX;
      }

      int oldAX = appleX;
      int oldAY = appleY;
      appleX = HEIGHT - 1 - oldAY;
      appleY = oldAX;

      int oldDX = dirX;
      dirX = -dirY;
      dirY = oldDX;
    }

    Sleep(150);
  }

  return 0;
}
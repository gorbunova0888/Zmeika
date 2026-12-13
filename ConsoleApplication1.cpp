#include <iostream>
#include <vector>
#include <conio.h>
#include <ctime>

using namespace std;

int main() {
  const int WIDTH = 15;
  const int HEIGHT = 10;

  vector<int> snakeX = { 5, 4, 3 };
  vector<int> snakeY = { 5, 5, 5 };

  int dirX = 1, dirY = 0;
  int appleX = 8, appleY = 5;
  int score = 0;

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
        if (isSnake) cout << "O ";
        else if (x == appleX && y == appleY) cout << "* ";
        else cout << ". ";
      }
      cout << "\n";
    }
    cout << "Score: " << score << "\n";

    if (_kbhit()) {
      char key = _getch();
      if (key == 'w' && dirY == 0) { dirX = 0; dirY = -1; }
      if (key == 's' && dirY == 0) { dirX = 0; dirY = 1; }
      if (key == 'a' && dirX == 0) { dirX = -1; dirY = 0; }
      if (key == 'd' && dirX == 0) { dirX = 1; dirY = 0; }
    }

    int newHeadX = snakeX[0] + dirX;
    int newHeadY = snakeY[0] + dirY;

    if (newHeadX < 0 || newHeadX >= WIDTH || newHeadY < 0 || newHeadY >= HEIGHT) {
      cout << "Game Over! Hit wall.\n";
      break;
    }

    bool dead = false;
    for (int i = 0; i < snakeX.size() - 1; i++) {
      if (snakeX[i] == newHeadX && snakeY[i] == newHeadY) {
        dead = true;
      }
    }
    if (dead) {
      cout << "Game Over! Hit yourself.\n";
      break;
    }

    snakeX.insert(snakeX.begin(), newHeadX);
    snakeY.insert(snakeY.begin(), newHeadY);

    if (newHeadX == appleX && newHeadY == appleY) {
      score++;
      while (true) {
        appleX = rand() % WIDTH;
        appleY = rand() % HEIGHT;
        bool onSnake = false;
        for (int i = 0; i < snakeX.size(); i++) {
          if (snakeX[i] == appleX && snakeY[i] == appleY) onSnake = true;
        }
        if (!onSnake) break;
      }
    } else {
      snakeX.pop_back();
      snakeY.pop_back();
    }
  }

  return 0;
}
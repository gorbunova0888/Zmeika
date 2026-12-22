/*************************************
 * Автор: Горбунова Настя            *
 * Задание: Змейка                   *
 ************************************/

#include <iostream>
#include <vector>
#include <conio.h>
#include <ctime>
#include <windows.h>

using namespace std;

int main() {
  int fieldWidth = 15;
  int fieldHeight = 10;
  constexpr int moveDelayMs = 150;
  constexpr int movesPerRotate = 10;
  constexpr int applesPerObstacle = 5;

  vector<int> snakeX = { 5, 4, 3 };
  vector<int> snakeY = { 5, 5, 5 };
  vector<int> obstacleX;
  vector<int> obstacleY;

  int dirX = 1;
  int dirY = 0;
  int appleX = 8;
  int appleY = 5;
  int score = 0;
  int moveCount = 0;

  bool isSnake = false;
  bool isObstacle = false;
  bool isDead = false;
  bool isPlaced = false;
  bool isFree = true;
  bool isApplePlaced = false;
  bool onSnake = false;

  char key = ' ';
  int newHeadX = 0;
  int newHeadY = 0;
  int obsX = 0;
  int obsY = 0;
  int tempWidth = 0;
  int oldX = 0;
  int oldY = 0;
  int oldAppleX = 0;
  int oldAppleY = 0;
  int oldDirX = 0;

  srand(time(0));

  while (true) {
    system("cls");

    for (int rowIndex = 0; rowIndex < fieldHeight; ++rowIndex) {
      for (int colIndex = 0; colIndex < fieldWidth; ++colIndex) {
        isSnake = false;
        isObstacle = false;

        for (int snakeIndex = 0; snakeIndex < (int)snakeX.size(); ++snakeIndex) {
          if (snakeX[snakeIndex] == colIndex && snakeY[snakeIndex] == rowIndex) {
            isSnake = true;
            break;
          }
        }

        for (int obstacleIndex = 0; obstacleIndex < (int)obstacleX.size(); ++obstacleIndex) {
          if (obstacleX[obstacleIndex] == colIndex && obstacleY[obstacleIndex] == rowIndex) {
            isObstacle = true;
            break;
          }
        }

        if (isSnake) {
          cout << "O ";
        } else if (isObstacle) {
          cout << "# ";
        } else if (colIndex == appleX && rowIndex == appleY) {
          cout << "* ";
        } else {
          cout << ". ";
        }
      }

      cout << "\n";
    }

    cout << "Score: " << score << "\n";
         << "Moves: " << moveCount<< "\n";

    if (_kbhit()) {
      key = _getch();

      if (key == 'w' && dirY == 0) {
        dirX = 0;
        dirY = -1;
      }

      if (key == 's' && dirY == 0) {
        dirX = 0;
        dirY = 1;
      }

      if (key == 'a' && dirX == 0) {
        dirX = -1;
        dirY = 0;
      }

      if (key == 'd' && dirX == 0) {
        dirX = 1;
        dirY = 0;
      }
    }

    newHeadX = snakeX[0] + dirX;
    newHeadY = snakeY[0] + dirY;

    newHeadX = (newHeadX + fieldWidth) % fieldWidth;
    newHeadY = (newHeadY + fieldHeight) % fieldHeight;

    isDead = false;

    for (int snakeIndex = 0; snakeIndex < (int)snakeX.size() - 1; ++snakeIndex) {
      if (snakeX[snakeIndex] == newHeadX && snakeY[snakeIndex] == newHeadY) {
        isDead = true;
      }
    }

    for (int obstacleIndex = 0; obstacleIndex < (int)obstacleX.size(); ++obstacleIndex) {
      if (obstacleX[obstacleIndex] == newHeadX && obstacleY[obstacleIndex] == newHeadY) {
        isDead = true;
      }
    }

    if (isDead) {
      cout << "Game Over! Hit yourself or obstacle.\n";
      break;
    }

    snakeX.insert(snakeX.begin(), newHeadX);
    snakeY.insert(snakeY.begin(), newHeadY);

    if (newHeadX == appleX && newHeadY == appleY) {
      ++score;

      if ((int)snakeX.size() == fieldWidth * fieldHeight) {
        cout << "You win! Final score: " << score << "\n";
        break;
      }

      if (score % applesPerObstacle == 0) {
        isPlaced = false;

        while (!isPlaced) {
          obsX = rand() % fieldWidth;
          obsY = rand() % fieldHeight;
          isFree = true;

          for (int snakeIndex = 0; snakeIndex < (int)snakeX.size(); ++snakeIndex) {
            if (snakeX[snakeIndex] == obsX && snakeY[snakeIndex] == obsY) {
              isFree = false;
            }
          }

          for (int obstacleIndex = 0; obstacleIndex < (int)obstacleX.size(); ++obstacleIndex) {
            if (obstacleX[obstacleIndex] == obsX && obstacleY[obstacleIndex] == obsY) {
              isFree = false;
            }
          }

          if (obsX == appleX && obsY == appleY) {
            isFree = false;
          }

          if (isFree) {
            obstacleX.push_back(obsX);
            obstacleY.push_back(obsY);
            isPlaced = true;
          }
        }
      }

      isApplePlaced = false;

      while (!isApplePlaced) {
        appleX = rand() % fieldWidth;
        appleY = rand() % fieldHeight;
        onSnake = false;

        for (int snakeIndex = 0; snakeIndex < (int)snakeX.size(); ++snakeIndex) {
          if (snakeX[snakeIndex] == appleX && snakeY[snakeIndex] == appleY) {
            onSnake = true;
          }
        }

        for (int obstacleIndex = 0; obstacleIndex < (int)obstacleX.size(); ++obstacleIndex) {
          if (obstacleX[obstacleIndex] == appleX && obstacleY[obstacleIndex] == appleY) {
            onSnake = true;
          }
        }

        if (!onSnake) {
          isApplePlaced = true;
        }
      }
    } else {
      snakeX.pop_back();
      snakeY.pop_back();
    }

    ++moveCount;

    if (moveCount % movesPerRotate == 0) {
      tempWidth = fieldWidth;
      fieldWidth = fieldHeight;
      fieldHeight = tempWidth;

      for (int snakeIndex = 0; snakeIndex < (int)snakeX.size(); ++snakeIndex) {
        oldX = snakeX[snakeIndex];
        oldY = snakeY[snakeIndex];
        snakeX[snakeIndex] = fieldHeight - 1 - oldY;
        snakeY[snakeIndex] = oldX;
      }

      for (int obstacleIndex = 0; obstacleIndex < (int)obstacleX.size(); ++obstacleIndex) {
         oldX = obstacleX[obstacleIndex];
         oldY = obstacleY[obstacleIndex];
         obstacleX[obstacleIndex] = fieldHeight - 1 - oldY;
         obstacleY[obstacleIndex] = oldX;
      }

      oldAppleX = appleX;
      oldAppleY = appleY;
      appleX = fieldHeight - 1 - oldAppleY;
      appleY = oldAppleX;

      oldDirX = dirX;
      dirX = -dirY;
      dirY = oldDirX;
    }

    Sleep(moveDelayMs);
  }

  return 0;
}
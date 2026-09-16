#include <GL/glut.h>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <cstdio>
#include "music.h"

const int WINDOW_W = 800;
const int WINDOW_H = 700;

/* All drawing coordinates are now directly in OpenGL's normalized range:
   X = -1..+1
   Y = -1..+1
*/

// Player Car Variables
// Member 1

float playerX = 0.0f;
float playerY = -0.771429f;


// Member 1

const float PLAYER_HALF_W = 0.105f;
const float ROAD_LEFT = -0.625f;
const float ROAD_RIGHT = 0.625f;

const float MOVE_SPEED = 0.01f;
bool moveLeftFlag = false;
bool moveRightFlag = false;

// Obstacle Variables
// Member 2 & Member

float obstacleX[3];
float obstacleY[3];
float obstacleSpeed = 0.008571f;
float roadOffset = 0.0f;
const float ROAD_MOVE_SPEED = 0.008571f;
float treeOffset = 0.0f;
const float TREE_MOVE_DISTANCE = 0.4f;

// LEVEL SPEED SETTINGS

const float EASY_SPEED = 0.008571f;
const float MEDIUM_SPEED = 0.017143f;
const float HARD_SPEED = 0.025714f;

// Speed increase inside each level
const float LEVEL_SPEED_INCREASE = 0.00005f;

const float SPEED_INCREASE_PER_SECOND = 0.000229f;

// Maximum speed in HARD level
const float MAX_ROAD_SPEED = 0.035000f;

// Life variables

bool lifeActive = false;
int life = 0;

float lifeX = 0.0f;
float lifeY = 1.10f;

int lifeTimer = 0;
const int LIFE_SPAWN_TIME = 1000;  //16 seconds

const char* difficulty = "EASY";
// Added individual speed difference for each obstacle
// obstacleSpeed remains unchanged as the common difficulty speed.
// These offsets make the 3 obstacles move at different speeds.

float obstacleSpeedOffset[3] = {0.0f, 0.002857f, -0.001429f};

// Member 4: distinct color for each obstacle

float obstacleColor[3][3] = {
    {1.0f, 1.0f, 0.0f},
    {1.0f, 0.55f, 0.0f},
    {1.0f, 0.4f, 0.0f}
};

// Game Variables
// Member 3 & Member 4

int score = 0;
bool gameStarted = false;
bool gameOver = false;
int elapsedSeconds = 0;
const float MAX_OBSTACLE_SPEED = 0.025714f;

// Common Drawing Functions
// Basic rectangle

void drawRect(float left, float bottom, float right, float top)
{
    glBegin(GL_POLYGON);

        glVertex2f(left, bottom);
        glVertex2f(right, bottom);
        glVertex2f(right, top);
        glVertex2f(left, top);

    glEnd();
}

// Basic circle

void drawCircle(float cx, float cy, float r, int segments = 32)
{
    glBegin(GL_POLYGON);

        for (int i = 0; i <= segments; ++i)
        {
            float a = 2.0f * 3.1415926f * i / segments;

            glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
        }

    glEnd();
}

void drawLife(float x, float y)
{
    glColor3f(1.0f, 0.8f, 0.0f);
    drawCircle(x, y, 0.035f);

    glColor3f(1.0f, 1.0f, 1.0f);
    drawCircle(x, y, 0.018f);
}

// Text coordinates are also now normalized

void drawStrokeText(float x, float y, float oldScale, const char* text)
{
    glPushMatrix();

    glTranslatef(x, y, 0.0f);

    glScalef(oldScale / 400.0f, oldScale / 350.0f, 1.0f);

    for (int i = 0; text[i] != '\0'; ++i)

        glutStrokeCharacter(GLUT_STROKE_MONO_ROMAN, text[i]);

    glPopMatrix();
}

// Member 1
// Player Car & Keyboard

void drawPlayerCar()
{
    glPushMatrix();

    glTranslatef(playerX, playerY, 0.0f);

    glColor3f(0.05f, 0.05f, 0.05f);

    drawRect(-0.095f, -0.028571f, 0.095f, 0.0f);

    glColor3f(0.82f, 0.04f, 0.03f);

    drawRect(-0.105f, 0.0f, 0.105f, 0.185714f);

    glColor3f(0.30f, 0.02f, 0.02f);

    drawRect(-0.11f, 0.0f, 0.11f, 0.022857f);

    glColor3f(0.70f, 0.03f, 0.02f);

    glBegin(GL_POLYGON);

        glVertex2f(-0.0775f, 0.185714f);
        glVertex2f(-0.0575f, 0.268571f);
        glVertex2f(0.0575f, 0.268571f);
        glVertex2f(0.0775f, 0.185714f);

    glEnd();

    glColor3f(0.06f, 0.16f, 0.22f);

    glBegin(GL_POLYGON);

        glVertex2f(-0.05f, 0.194286f);
        glVertex2f(-0.0375f, 0.248571f);
        glVertex2f(0.0375f, 0.248571f);
        glVertex2f(0.05f, 0.194286f);

    glEnd();

    glColor3f(0.75f, 0.75f, 0.75f);

    drawRect(-0.00375f, 0.197143f, 0.00375f, 0.245714f);

    glColor3f(0.02f, 0.02f, 0.02f);

    drawCircle(-0.1075f, 0.042857f, 0.0275f);
    drawCircle(0.1075f, 0.042857f, 0.0275f);

    drawCircle(-0.1075f, 0.145714f, 0.0275f);
    drawCircle(0.1075f, 0.145714f, 0.0275f);

    glColor3f(0.65f, 0.65f, 0.65f);

    drawCircle(-0.1075f, 0.042857f, 0.01f);
    drawCircle(0.1075f, 0.042857f, 0.01f);

    drawCircle(-0.1075f, 0.145714f, 0.01f);
    drawCircle(0.1075f, 0.145714f, 0.01f);

    glColor3f(1.0f, 0.92f, 0.45f);

    drawCircle(-0.0725f, 0.02f, 0.0125f);
    drawCircle(0.0725f, 0.02f, 0.0125f);

    glColor3f(0.08f, 0.08f, 0.08f);

    drawRect(-0.0325f, 0.0f, 0.0325f, 0.014286f);

    glPopMatrix();
}

// Member 1: Key press (flag ON)

void specialKeyboard(int key, int x, int y)
{
    if (key == GLUT_KEY_LEFT)
        moveLeftFlag = true;

    else if (key == GLUT_KEY_RIGHT)
        moveRightFlag = true;
}

// Member 1: Key release (flag OFF)

void specialKeyboardUp(int key, int x, int y)
{
    if (key == GLUT_KEY_LEFT){

         moveLeftFlag = false;
    }


    else if (key == GLUT_KEY_RIGHT){

           moveRightFlag = false;
    }

}

// Member 2
// Obstacle System

void drawObstacle()
{
    // Member 2: draw all 3 obstacles

    for (int i = 0; i < 3; i++)
    {
        glPushMatrix();

        glTranslatef(obstacleX[i], obstacleY[i], 0.0f);

        if (i == 0)
        {
            // Obstacle 0: Simple enemy car

            glColor3f(obstacleColor[i][0], obstacleColor[i][1], obstacleColor[i][2]);

            drawRect(-0.095f, -0.071429f, 0.095f, 0.057143f);

            glBegin(GL_TRIANGLES);

                glVertex2f(-0.0625f, 0.057143f);
                glVertex2f(0.0625f, 0.057143f);
                glVertex2f(0.0f, 0.108571f);

            glEnd();

            // Wheels - Circles

            glColor3f(0.05f, 0.05f, 0.05f);

            drawCircle(-0.0625f, -0.077143f, 0.0225f);
            drawCircle(0.0625f, -0.077143f, 0.0225f);
        }

        else if (i == 1)
        {
            // Obstacle 1: Road barrier

            glColor3f(obstacleColor[i][0], obstacleColor[i][1], obstacleColor[i][2]);

            drawRect(-0.09f, -0.057143f, 0.09f, 0.057143f);

            // White stripe band

            glColor3f(1.0f, 1.0f, 1.0f);

            drawRect(-0.09f, -0.011429f, 0.09f, 0.011429f);

            // Support legs

            glColor3f(0.15f, 0.15f, 0.15f);

            drawRect(-0.075f, -0.1f, -0.055f, -0.057143f);

            drawRect(0.055f, -0.1f, 0.075f, -0.057143f);

            // Reflector lights

            glColor3f(1.0f, 0.0f, 0.0f);

            drawCircle(-0.06f, 0.0f, 0.0125f);
            drawCircle(0.06f, 0.0f, 0.0125f);
        }

        else
        {
            // Obstacle 2: Traffic cone

            glColor3f(0.1f, 0.1f, 0.1f);

            drawRect(-0.075f, -0.071429f, 0.075f, -0.042857f);

            // Cone body

            glColor3f(obstacleColor[i][0], obstacleColor[i][1], obstacleColor[i][2]);

            glBegin(GL_TRIANGLES);

                glVertex2f(-0.06f, -0.042857f);
                glVertex2f(0.06f, -0.042857f);
                glVertex2f(0.0f, 0.1f);

            glEnd();

            // White stripe

            glColor3f(1.0f, 1.0f, 1.0f);

            drawRect(-0.04f, -0.008571f, 0.04f, 0.011429f);

            // Rounded top tip

            glColor3f(obstacleColor[i][0], obstacleColor[i][1], obstacleColor[i][2]);

            drawCircle(0.0f, 0.1f, 0.01f);
        }

        glPopMatrix();
    }
}

void resetObstacle()
{
    // Member 2: random position reset for all 3 obstacles

    bool laneUsed[5] = {false, false, false, false, false};

    for (int i = 0; i < 3; i++)
    {
        if (i == 0){

             obstacleY[i] = 1.0f;
        }


        else if (i == 1){

            obstacleY[i] = 1.857143f;
        }

        else{

            obstacleY[i] = 2.714286f;
        }


        int random_position = rand() % 5;

        while (laneUsed[random_position])

            random_position = rand() % 5;

        laneUsed[random_position] = true;

        if (random_position == 0){

             obstacleX[i] = -0.525f;
        }

        else if (random_position == 1){

            obstacleX[i] = -0.2625f;
        }

        else if (random_position == 2){

            obstacleX[i] = 0.0f;
        }

        else if (random_position == 3){

              obstacleX[i] = 0.2625f;
        }


        else{

              obstacleX[i] = 0.525f;
        }
    }
}

// Member 3
// Collision & Game Over

const float PLAYER_HALF_H = 0.134286f;
const float OBSTACLE_HALF_W = 0.1f;
const float OBSTACLE_HALF_H = 0.114286f;

bool checkCollision()
{
    float playerCenterY = playerY + 0.1f;

    for (int i = 0; i < 3; i++)
    {
        bool overlapX = fabs(playerX - obstacleX[i]) < (PLAYER_HALF_W + OBSTACLE_HALF_W);

        bool overlapY = fabs(playerCenterY - obstacleY[i]) < (PLAYER_HALF_H + OBSTACLE_HALF_H);

        if (overlapX && overlapY){

              return true;
        }
    }

    return false;
}

int getCollidingObstacle()
{
    float playerCenterY = playerY + 0.1f;

    for (int i = 0; i < 3; i++)
    {
        bool overlapX = fabs(playerX - obstacleX[i]) < (PLAYER_HALF_W + OBSTACLE_HALF_W);

        bool overlapY = fabs(playerCenterY - obstacleY[i]) < (PLAYER_HALF_H + OBSTACLE_HALF_H);

        if (overlapX && overlapY){

              return i;
        }
    }

    return -1;
}

// Start Screen

void drawStartScreen()
{
    glColor3f(0.04f, 0.07f, 0.10f);

    drawRect(-0.75f, -0.685714f, 0.75f, 0.685714f);

    glColor3f(0.0f, 0.75f, 0.35f);

    drawRect(-0.625f, 0.414286f, 0.625f, 0.431429f);

    glColor3f(1.0f, 0.75f, 0.05f);

    glLineWidth(4.0f);

    drawStrokeText(-0.3625f, 0.214286f, 0.28f, "CAR DODGE GAME");

    glColor3f(0.75f, 0.85f, 0.90f);

    glLineWidth(2.0f);

    drawStrokeText(-0.3375f, 0.071429f, 0.16f, "DODGE THE OBSTACLES");

    glColor3f(1.0f, 1.0f, 1.0f);

    drawStrokeText(-0.3625f, -0.1f, 0.15f, "LEFT / RIGHT ARROW = MOVE");

    glColor3f(0.0f, 0.9f, 0.45f);

    glLineWidth(3.0f);

    drawStrokeText(-0.3625f, -0.3f, 0.18f, "PRESS ENTER TO START");

    glColor3f(1.0f, 0.75f, 0.05f);

    drawRect(-0.625f, -0.428571f, 0.625f, -0.411429f);
}

void drawGameOverText()
{
    glColor3f(0.08f, 0.08f, 0.08f);

    drawRect(-0.75f, -0.542857f, 0.75f, 0.371429f);

    glColor3f(1.0f, 1.0f, 1.0f);

    glLineWidth(3.0f);

    drawStrokeText(-0.475f, -0.068571f, 0.4f, "GAME OVER");

    glLineWidth(2.0f);

    drawStrokeText(-0.4325f, -0.2f, 0.15f, "PRESS ENTER TO RESTART");

    char timeText[40];

    sprintf(timeText, "TIME: %d SEC", elapsedSeconds);

    drawStrokeText(-0.225f, -0.314286f, 0.15f, timeText);

    char scoreTextGO[40];

    sprintf(scoreTextGO, "SCORE: %d",score);

    drawStrokeText(-0.225f, -0.4f, 0.15f, scoreTextGO);
}


// Member 4
// Score & Difficulty

void gameTimer(int value)
{
    if (gameStarted && !gameOver)
    {
        elapsedSeconds++;

        // EASY LEVEL
        // 0 - 39 seconds

        if (elapsedSeconds < 40)
        {
            difficulty = "EASY";

            // EASY speed gradually increases
            obstacleSpeed = EASY_SPEED + (elapsedSeconds * LEVEL_SPEED_INCREASE);

            // EASY cannot reach MEDIUM speed
            if (obstacleSpeed >= MEDIUM_SPEED)
                obstacleSpeed = MEDIUM_SPEED - 0.0001f;
        }

        // MEDIUM LEVEL
        // 40 - 119 seconds

        else if (elapsedSeconds < 120)
        {
            difficulty = "MEDIUM";

            // MEDIUM starts from MEDIUM_SPEED
            // and gradually becomes faster
            obstacleSpeed = MEDIUM_SPEED + ((elapsedSeconds - 40) * LEVEL_SPEED_INCREASE);

            // MEDIUM cannot reach HARD speed
            if (obstacleSpeed >= HARD_SPEED)
                obstacleSpeed = HARD_SPEED - 0.0001f;
        }

        // HARD LEVEL
        // 120 seconds and above

        else
        {
            difficulty = "HARD";

            // HARD starts from HARD_SPEED
            // and gradually becomes faster
            obstacleSpeed = HARD_SPEED + ((elapsedSeconds - 120) * LEVEL_SPEED_INCREASE);

            // Maximum HARD speed
            if (obstacleSpeed > MAX_ROAD_SPEED)
                obstacleSpeed = MAX_ROAD_SPEED;
        }
    }

    // Call gameTimer again after 1 second
    glutTimerFunc(1000, gameTimer, 0);
}
// Member 4: live score HUD shown while playing

void drawScoreText()
{
    char scoreText[40];

    sprintf(scoreText, "SCORE: %d", score);

    char lifeText[40];

     sprintf(lifeText, "LIFE: %d", life);

    char levelText[40];

    sprintf(levelText, "LEVEL: %s", difficulty);

    glColor3f(1.0f, 1.0f, 1.0f);
    glLineWidth(2.0f);

    drawStrokeText(-0.975f, 0.914286f, 0.15f, scoreText);

    drawStrokeText(-0.20f, 0.914286f, 0.15f, lifeText);

    drawStrokeText(0.40f, 0.914286f, 0.15f, levelText);
}
// Member 5
// Road & Background

void drawRoad()
{
    // Member-5: Road surface

    glColor3f(0.2f, 0.2f, 0.2f);

    drawRect(-0.625f, -1.0f, 0.625f, 1.0f);

    // Moving lane markings

    glPushMatrix();

    glTranslatef(0.0f, roadOffset, 0.0f);

    glColor3f(1.0f, 1.0f, 1.0f);

    // Multiple lane markings

    for (int i = -5; i <= 5; i++)
    {
        float y = i * 0.371429f;

        drawRect(-0.02625f, y, 0.02625f, y + 0.171429f);
    }

    glPopMatrix();
}

void drawBackground()
{
    // Member 5: Background

    glColor3f(0.0f, 0.6f, 0.2f);

    drawRect(-1.0f, -1.0f, -0.625f, 1.0f);

    drawRect(0.625f, -1.0f, 1.0f, 1.0f);
}

// Member 5: simple trees decorating the grass on both sides

void drawEnvironment()
{
    glPushMatrix();

    // Move trees with the road

    glTranslatef(0.0f, treeOffset, 0.0f);

    // Tree trunks

    glColor3f(0.36f, 0.20f, 0.09f);

    for (float y = -1.314286f; y <= 1.314286f; y += 0.4f)
    {
        // Left tree trunk

        drawRect(-0.8375f, y, -0.7875f, y + 0.114286f);

        // Right tree trunk

        drawRect(0.7875f, y, 0.8375f, y + 0.114286f);
    }

    // Tree leaves

    glColor3f(0.08f, 0.45f, 0.12f);

    for (float y = -1.314286f; y <= 1.314286f; y += 0.4f)
    {
        // Left tree

        drawCircle(-0.8125f, y + 0.214286f, 0.0875f);

        // Right tree

        drawCircle(0.8125f, y + 0.214286f, 0.0875f);
    }

    glPopMatrix();
}

// Game Update
// Member 1 (movement) + Member 2 + 3 + 4

void update(int value)
{
    if (!gameStarted)
    {
        glutPostRedisplay();

        glutTimerFunc(16, update, 0);

        return;
    }

        // Life movement

       lifeTimer++;

        if (!lifeActive && lifeTimer >= LIFE_SPAWN_TIME)
        {
            lifeTimer = 0;

            lifeX = (-210 + (rand() % 5) * 105) / 400.0f;
            lifeY = 1.10f;

            lifeActive = true;
        }

      if (lifeActive)
      {
          lifeY -= obstacleSpeed;

           if (lifeY < -1.10f)
           {
              lifeActive = false;
           }
      }

    // Road movement to create forward driving effect

    roadOffset -= obstacleSpeed;

    if (roadOffset <= -1.1f)
    {
        roadOffset += 1.1f;
    }

    // Tree movement

    treeOffset -= obstacleSpeed;

    if (treeOffset <= -0.4f)
    {
        treeOffset += 0.4f;
    }

    // Member 1: Player smooth movement

    if (moveLeftFlag)
        playerX -= MOVE_SPEED;

    if (moveRightFlag)
        playerX += MOVE_SPEED;

    // Boundary limit

    if (playerX < ROAD_LEFT + PLAYER_HALF_W)
        playerX = ROAD_LEFT + PLAYER_HALF_W;

    if (playerX > ROAD_RIGHT - PLAYER_HALF_W)
        playerX = ROAD_RIGHT - PLAYER_HALF_W;

    // Member 2:
    // Obstacle movement and reset

    if (!gameOver)
    {
        for (int i = 0; i < 3; i++)
        {
            // Each obstacle has a different speed.

            obstacleY[i] -= (obstacleSpeed + obstacleSpeedOffset[i]);

            if (obstacleY[i] <= -1.0f)
            {
                score++;

                /*if (score % 5 == 0 &&
                    obstacleSpeed < MAX_OBSTACLE_SPEED)
                    obstacleSpeed += 0.3f / 350.0f;*/

                // Put the reset obstacle farther ahead of
                // the obstacle that is currently highest.

                float highestY = 1.0f;

                for (int j = 0; j < 3; j++)
                {
                    if (j != i &&
                        obstacleY[j] > highestY)

                        highestY = obstacleY[j];
                }

                // Extra random gap keeps the obstacles separated.

                obstacleY[i] = highestY + 0.714286f + (rand() % 151) * 0.002857f;

                int random_position = rand() % 5;

                bool laneTaken;

                do
                {
                    laneTaken = false;

                    for (int j = 0; j < 3; j++)
                    {
                        if (j == i)
                            continue;

                        float candidateX;

                        if (random_position == 0){

                             candidateX = -0.525f;
                        }

                        else if (random_position == 1){

                            candidateX = -0.2625f;
                        }

                        else if (random_position == 2){

                             candidateX = 0.0f;
                        }

                        else if (random_position == 3){

                            candidateX = 0.2625f;
                        }

                        else{

                              candidateX = 0.525f;
                        }

                        if (obstacleY[j] > 0.571429f && fabs(obstacleX[j] - candidateX) < 0.0025f)
                        {
                            laneTaken = true;

                            random_position = rand() % 5;

                            break;
                        }
                    }
                }

                while (laneTaken);

                if (random_position == 0){

                      obstacleX[i] = -0.525f;
                }

                else if (random_position == 1){

                    obstacleX[i] = -0.2625f;
                }

                else if (random_position == 2){

                     obstacleX[i] = 0.0f;
                }

                else if (random_position == 3){

                     obstacleX[i] = 0.2625f;
                }

                else{

                     obstacleX[i] = 0.525f;
                }
            }
        }
    }

        // Life collection

    if (!gameOver && lifeActive)
    {
        float playerCenterY = playerY + 0.1f;

        bool overlapX = fabs(playerX - lifeX) < (PLAYER_HALF_W + 0.035f);

        bool overlapY = fabs(playerCenterY - lifeY) < (PLAYER_HALF_H + 0.035f);

        if (overlapX && overlapY)
        {
            lifeActive = false;
            life++;

            score += 10;
        }
    }

         // Member 3:
      // Collision detection and Game Over

      if (!gameOver && checkCollision())
      {
          int hitObstacle = getCollidingObstacle();

          if (life > 0)
          {
             life--;

              // Remove the obstacle that hit the player
              if (hitObstacle != -1)
              {
                  obstacleY[hitObstacle] = 2.0f;
              }
          }
          else
          {
              gameOver = true;

              playCollisionSound();
          }
      }

      // Keep updating and refreshing the game
      glutPostRedisplay();
      glutTimerFunc(16, update, 0);
}

// Keyboard
void keyboard(unsigned char key, int x, int y)
{
    // Start game on Enter key

    if (!gameStarted && key == 13)
    {
        gameStarted = true;

        elapsedSeconds = 0;

        // Start from EASY level

        difficulty = "EASY";

        obstacleSpeed = EASY_SPEED;

        glutPostRedisplay();

        return;
    }

    // Restart game on Enter key after Game Over

    if (gameOver && key == 13)
    {
        playerX = 0.0f;

        score = 0;

        life = 0;
        lifeActive = false;
        lifeTimer = 0;

        // Restart from EASY level
        obstacleSpeed = EASY_SPEED;

        difficulty = "EASY";

        gameOver = false;

        elapsedSeconds = 0;

        resetObstacle();

        startMusic();

        glutPostRedisplay();
    }
}
// Display

void display()
{
    if (!gameStarted)
    {
        glClearColor(0.02f, 0.04f, 0.06f, 1.0f);

        glClear(GL_COLOR_BUFFER_BIT);

        drawStartScreen();

        glutSwapBuffers();

        return;
    }

    if (gameOver){

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    }

    else{

         glClearColor(0.08f, 0.12f, 0.16f, 1.0f);
    }

    glClear(GL_COLOR_BUFFER_BIT);

    drawBackground();

    drawEnvironment();

    drawRoad();

    drawPlayerCar();

    drawObstacle();

    if (lifeActive)
    {
      drawLife(lifeX, lifeY);
    }

    if (!gameOver)
        drawScoreText();

    if (gameOver)
        drawGameOverText();

    glutSwapBuffers();
}


// Initialization

void initializeGame()
{
    // Member 2: give obstacles a starting random position

    srand(time(0));

    resetObstacle();

     startMusic();
}


int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(WINDOW_W, WINDOW_H);

    glutCreateWindow("Car Dodge Game");

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    glMatrixMode(GL_MODELVIEW);

    glLoadIdentity();

    initializeGame();

    glutDisplayFunc(display);

    glutKeyboardFunc(keyboard);

    glutSpecialFunc(specialKeyboard);

    glutSpecialUpFunc(specialKeyboardUp);

    glutTimerFunc(16, update, 0);

    glutTimerFunc(1000, gameTimer, 0);

    glutMainLoop();

    return 0;
}

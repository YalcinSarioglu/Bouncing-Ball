#include "raylib.h"

int main(void) {
  // Initialization
  const int screenWidth = 1250;
  const int screenHeight = 1000;

  InitWindow(screenWidth, screenHeight, "Bouncing Ball Simulation");

  // Ball state
  Vector2 initialBallPosition = {(float)screenWidth / 2,
                                 (float)screenHeight / 2};
  Vector2 initialBallSpeed = {-5.0f, 0.0f};
  Vector2 ballPosition = initialBallPosition;
  Vector2 ballSpeed = initialBallSpeed; // Initial horizontal speed
  int ballRadius = 20;

  // Restart Button State
  Rectangle restartBtn = {screenWidth - 120, 20, 110, 40};
  bool btnHovered = false;

  // Physics constants
  const float gravity = 0.5f;
  const float bounceDamping = -0.8f; // Loses 20% of energy per bounce

  SetTargetFPS(60);

  // Main game/super loop
  while (!WindowShouldClose()) {
    // Update button interaction
    btnHovered = CheckCollisionPointRec(GetMousePosition(), restartBtn);
    if (btnHovered && IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
      ballPosition = initialBallPosition;
      ballSpeed = initialBallSpeed;
    } else if (!btnHovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
      // Set new starting position from mouse click
      initialBallPosition = GetMousePosition();
      ballPosition = initialBallPosition;
      ballSpeed = initialBallSpeed;
    }

    // Update physics
    ballSpeed.y += gravity;

    // Update position
    ballPosition.x += ballSpeed.x;
    ballPosition.y += ballSpeed.y;

    // Wall collision (Horizontal)
    if ((ballPosition.x >= (screenWidth - ballRadius)) ||
        (ballPosition.x <= ballRadius)) {
      ballSpeed.x *= -1.0f; // Perfect elastic collision horizontally
      // Prevent sticking
      if (ballPosition.x > (screenWidth - ballRadius))
        ballPosition.x = screenWidth - ballRadius;
      else if (ballPosition.x < ballRadius)
        ballPosition.x = ballRadius;
    }

    // Floor and Ceiling collision (Vertical)
    if ((ballPosition.y >= (screenHeight - ballRadius)) ||
        (ballPosition.y <= ballRadius)) {
      ballSpeed.y *= bounceDamping; // Inelastic collision
      // Prevent sticking
      if (ballPosition.y > (screenHeight - ballRadius))
        ballPosition.y = screenHeight - ballRadius;
      else if (ballPosition.y < ballRadius)
        ballPosition.y = ballRadius;

      // Apply a bit of ground friction if it's rolling/sliding
      if (ballPosition.y == (screenHeight - ballRadius)) {
        ballSpeed.x *= 0.99f;
      }
    }

    // Draw
    BeginDrawing();
    ClearBackground(RAYWHITE);

    // Draw our physics entity
    DrawCircleV(ballPosition, (float)ballRadius, MAROON);

    // Draw some debug information
    DrawText("Super Loop Running...", 10, 10, 20, DARKGRAY);
    DrawText("Click anywhere to drop ball", 10, 40, 20, GRAY);

    // Draw Restart Button
    DrawRectangleRec(restartBtn, btnHovered ? LIGHTGRAY : GRAY);
    DrawRectangleLines((int)restartBtn.x, (int)restartBtn.y,
                       (int)restartBtn.width, (int)restartBtn.height, DARKGRAY);
    DrawText("RESTART", (int)restartBtn.x + 10, (int)restartBtn.y + 10, 20,
             DARKGRAY);
    DrawText(TextFormat("Velocity: [%.1f, %.1f]", ballSpeed.x, ballSpeed.y), 10,
             70, 20, DARKGRAY);
    DrawText(
        TextFormat("Position: [%.1f, %.1f]", ballPosition.x, ballPosition.y),
        10, 100, 20, DARKGRAY);

    EndDrawing();
  }

  // De-Initialization
  CloseWindow();

  return 0;
}

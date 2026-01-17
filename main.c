#include "raylib.h"
#include "raymath.h"
#include <stdio.h>

const int screenWidth = 400;
const int screenHeight = 400;

enum { maxBallCount = 10 };

typedef struct {
  Vector2 position;
  Vector2 velocity;
  float radius;
} Ball;

int ballCount = 0;
Ball list[maxBallCount];

void add_ball(Ball b) {
  if (ballCount < maxBallCount) {
    list[ballCount] = b;
    ballCount++;
  }
}

void draw_ball(Ball *b) { DrawCircleV(b->position, b->radius, ORANGE); }
void apply_gravity(Ball *b, float deltaTime) {
  Vector2 gravity = {.x = 1, .y = 5};
  b->velocity = Vector2Add(b->velocity, gravity);
  b->position = Vector2Add(b->position, Vector2Scale(b->velocity, deltaTime));
}

void check_boundary(Ball *b) {
  if (b->position.x < b->radius) {
    //    Vector2 displacement = Vector2Subtract((Vector2) {.x = 0, }, Vector2
    //    v2)
    b->position.x += b->radius - (b->position.x);
    b->velocity.x *= -1;
  } else if (b->position.x > screenWidth - b->radius) {
    b->position.x -= b->position.x - (screenWidth - b->radius);
    b->velocity.x *= -1;
  }
  if (b->position.y < b->radius) {
    b->position.y += b->radius - (b->position.y);
    b->velocity.y *= -1;
  } else if (b->position.y > screenHeight - b->radius) {
    b->position.y -= (b->position.y) - (screenHeight - b->radius);
    b->velocity.y *= -1;
  }
}

int main(void) {

  InitWindow(screenWidth, screenHeight, "Balls");
  SetTargetFPS(120); // Set our game to run at 60 frames-per-second
  Ball b1 = {.position = {.x = 200, .y = 200}, .radius = 10.f};
  b1.velocity.x = 10;

  add_ball(b1);
  b1.radius += 10;
  add_ball(b1);

  int fps = 0;
  float deltaTime = 0;

  while (!WindowShouldClose()) // Detect window close button or ESC key
  {
    BeginDrawing();

    ClearBackground(BLACK);
    fps = GetFPS();

    deltaTime = 1.0f / fps;
    if (deltaTime > 1000) {
      deltaTime = 1.0f / 60;
    }

    for (int i = 0; i < ballCount; i++) {
      Ball *b = &list[i];

      apply_gravity(b, deltaTime);
      check_boundary(b);
      draw_ball(b);
    }

    //    printf("fps: %f\n", 1.0f / GetFPS());
    //   printf("b.y: %f\n", b.position.y);
    //  printf("b.velocity: %f\n", b.velocity.y);
    EndDrawing();
  }

  CloseWindow(); // Close window and OpenGL context

  return 0;
}

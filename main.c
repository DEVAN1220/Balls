#include "raylib.h"
#include "raymath.h"
#include <stdio.h>

const int screenWidth = 1000;
const int screenHeight = 1000;

enum { maxBallCount = 1000 };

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

void draw_ball(Ball *list) {
  for (int i = 0; i < ballCount; i++) {
    Ball *b = &list[i];
    Color c = {.r = 100, .g = 100, .b = 100, .a = 255};
    DrawCircleV(b->position, b->radius, c);
  }
}
void apply_gravity(Ball *b, float deltaTime) {
  Vector2 gravity = {.x = 0, .y = 5};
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

void apply_collision(Ball *list) {
  // loop through list -> check

  for (int i = 0; i < ballCount; ++i) {
    for (int j = i + 1; j < ballCount; ++j) {
      Ball *b1 = &list[i];
      Ball *b2 = &list[j];

      Vector2 impactVector = Vector2Subtract(b2->position, b1->position);
      float d = Vector2Length(impactVector);

      if (d < b1->radius + b2->radius) {
        // === Position Correction ===
        float overlap = (b1->radius + b2->radius) - d;
        Vector2 dir = Vector2Normalize(impactVector);
        b1->position =
            Vector2Subtract(b1->position, Vector2Scale(dir, overlap * 0.5));
        b2->position =
            Vector2Add(b2->position, Vector2Scale(dir, overlap * 0.5));

        // === Velocity Update (Elastic Collision) ===
        Vector2 n = dir;
        float v1n = Vector2DotProduct(b1->velocity, n);
        float v2n = Vector2DotProduct(b2->velocity, n);

        // Equal mass collision
        float impulse = 2 * (v1n - v2n) / 2.0f;

        b1->velocity = Vector2Subtract(b1->velocity, Vector2Scale(n, impulse));
        b2->velocity = Vector2Add(b2->velocity, Vector2Scale(n, impulse));
      }
    }
  }
}

void sort_list() {}

int main(void) {
  InitWindow(screenWidth, screenHeight, "Balls");
  SetTargetFPS(120); // Set our game to run at 60 frames-per-second
  Ball b1 = {.position = {.x = 200, .y = 200}, .radius = 5.f};
  b1.velocity.x = 1;

  add_ball(b1);
  b1.position.x += 6;
  b1.position.y += 1;
  add_ball(b1);

  for (int i = 0; i < 1000; ++i) {

    b1.position.x += 6;
    b1.position.y += 1;
    add_ball(b1);
  }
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

    apply_collision(list);

    for (int i = 0; i < ballCount; i++) {
      Ball *b = &list[i];

      apply_gravity(b, deltaTime);
      check_boundary(b);
    }

    draw_ball(list);

    //    printf("fps: %f\n", 1.0f / GetFPS());
    //   printf("b.y: %f\n", b.position.y);
    //  printf("b.velocity: %f\n", b.velocity.y);
    EndDrawing();
  }

  CloseWindow(); // Close window and OpenGL context

  return 0;
}

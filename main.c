#include "raylib.h"
#include "raymath.h"
#include <stdio.h>
#include <stdlib.h>

const int screenWidth = 500;
const int screenHeight = 500;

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
    Color c = {
        .r = ((float)i / (float)ballCount) * 255, .g = 100, .b = 100, .a = 255};
    DrawCircleV(b->position, b->radius, c);
  }
}
void apply_gravity(Ball *b, float deltaTime) {
  Vector2 gravity = {.x = 0, .y = 2};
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

void apply_collision(Ball *b1, Ball *b2) {
  Vector2 impactVector = Vector2Subtract(b2->position, b1->position);
  float d = Vector2Length(impactVector);

  if (d < b1->radius + b2->radius) {
    // === Position Correction ===
    float overlap = (b1->radius + b2->radius) - d;
    Vector2 dir = Vector2Normalize(impactVector);
    b1->position =
        Vector2Subtract(b1->position, Vector2Scale(dir, overlap * 0.5));
    b2->position = Vector2Add(b2->position, Vector2Scale(dir, overlap * 0.5));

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

void check_collision(Ball *list) {
  // this function was written using AI.

  for (int i = 0; i < ballCount; ++i) {
    int j = i + 1;

    Ball *b1 = &list[i];

    float right = b1->position.x + b1->radius;
    float up = b1->position.y + b1->radius;

    float down = b1->position.y - b1->radius;
    while (j < ballCount) {
      Ball *b2 = &list[j];
      if (b2->position.x - b2->radius > right) {
        break;
      } else if (b2->position.y - b2->radius > down &&
                 b2->position.y + b2->radius > up) {

        apply_collision(b1, b2);
      }

      j++;
    }
  }
}

int compare_x(const void *b1, const void *b2) {
  return (*(Ball *)b1).position.x > (*(Ball *)b2).position.x ? 1 : -1;
}
int compare_y(const void *b1, const void *b2) {
  return (*(Ball *)b1).position.y > (*(Ball *)b2).position.y ? 1 : -1;
}

void sort_list_x(Ball *list) {
  qsort(list, ballCount, sizeof(Ball), compare_x);
}

int main(void) {
  InitWindow(screenWidth, screenHeight, "Balls");
  SetTargetFPS(120);

  Ball b1 = {.position = {.x = 200, .y = 200}, .radius = 5.f};
  b1.velocity.x = 1;

  add_ball(b1);
  b1.position.x += 6;
  b1.position.y += 1;
  add_ball(b1);

  for (int i = 0; i < 100; ++i) {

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
    DrawFPS(10, 10);

    deltaTime = 1.0f / fps;
    if (deltaTime > 1000) {
      deltaTime = 1.0f / 60;
    }
    sort_list_x(list);

    check_collision(list);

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

#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

#define WIDTH 1980
#define HEIGHT 1250
#define TITLE "Balls and their admirers"
#define BALL_COUNT 100
#define FPS 60
#define VEL_MAX 5
#define RADIUS_MAX 40
#define RADIUS_MIN 5

Color COLORS[] = {
    LIGHTGRAY, GRAY,   DARKGRAY, YELLOW,     GOLD,      ORANGE,  PINK,
    RED,       MAROON, GREEN,    LIME,       DARKGREEN, SKYBLUE, BLUE,
    DARKBLUE,  PURPLE, VIOLET,   DARKPURPLE, BEIGE,     BROWN,   DARKBROWN,
};
// Definition of Ball
// Ball stores state and other properties
typedef struct ball {
  int posx;
  int posy;
  int velx;
  int vely;
  int radius;
  Color color;
  struct ball *follows;
} Ball;

Ball balls[BALL_COUNT];

/**
 * @brief Initializes a ball with random values
 *
 * @param p is the address where you want the ball to be stored
 * @return Ball P a ball with random values
 */
Ball *init_ball_random(Ball *p) {
  
  p->posx = rand() % WIDTH;
  p->posy = rand() % HEIGHT;

  p->velx = 0;
  p->vely = 0;
  while (p->velx == 0 && p->vely == 0) {
    p->velx = (rand() % (2 * VEL_MAX + 1)) - VEL_MAX;
    p->vely = (rand() % (2 * VEL_MAX + 1)) - VEL_MAX;
  }
  p->radius = rand() % (RADIUS_MAX - RADIUS_MIN) + RADIUS_MIN;

  p->color = COLORS[rand() % sizeof(COLORS) / sizeof(COLORS[0])];

  do {
    p->follows = &balls[rand() % BALL_COUNT];
  } while (p == p->follows);

  return p;
}

/**
 * @brief Initializes BALL_COUNT amount of random balls 
 * 
 */
void init_balls_random() {

  for (int i = 0; i < BALL_COUNT; i++) {
    init_ball_random(&balls[i]);
  }

 
}

Ball *draw_ball(Ball *p) {
  DrawCircle(p->posx, p->posy, p->radius, p->color);

  return p;
}

// Updates the positions of balls according to their velocities
Ball *update_pos(Ball *p) {
  // pos = max(0,min(newPosition,maxPos))
  p->posx = (WIDTH + p->posx + p->velx) %
            WIDTH; // `WIDTH +` because C uses truncated division
  p->posy = (HEIGHT + p->posy + p->vely) % HEIGHT;
  return p;
}

// Updates the velocity of a ball so that it follows the leading ball
Ball *update_vel_for_following(Ball *p) {
  int errx = p->follows->posx - p->posx;
  int erry = p->follows->posy - p->posy;
  p->velx = errx > 0 ? 1 : -1;
  p->vely = erry > 0 ? 1 : -1;
  return p;
}

// Update all elements
void update_elements() {
  for (size_t i = 0; i < _Countof balls; ++i) {
    draw_ball(update_pos(update_vel_for_following(&balls[i])));
  }
}

int main() {
  InitWindow(WIDTH, HEIGHT, TITLE);
  SetTargetFPS(FPS);

  init_balls_random();

  while (!WindowShouldClose()) // Detect window close button or ESC key
  {
    BeginDrawing();
    update_elements();
    ClearBackground(RAYWHITE);
    EndDrawing();
  }
}
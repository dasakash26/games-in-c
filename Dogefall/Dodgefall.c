#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>

#define WORLD_WIDTH 3000
#define WORLD_HEIGHT 2000
#define SCREEN_WIDTH 1600
#define SCREEN_HEIGHT 900
#define GRID_SIZE 100
#define PLAYER_SIZE 80
#define PLAYER_SPEED 250
#define MAX_BALLS 80
#define BALL_SPEED 200
#define BALL_SPAWN_INTERVAL 0.2f

typedef enum {
  STATE_MENU,
  STATE_PLAYING,
  STATE_PAUSED,
  STATE_GAME_OVER
} GameState;

typedef struct {
  Vector2 center;
  float radius;
  Color color;
  bool active;
} Circle;

typedef struct {
  GameState state;
  Rectangle player;
  Color playerColor;
  int playerHealth;
  Camera2D camera;
  float ballSpawnTimer;
  Circle balls[MAX_BALLS];
  int activeBallCnt;
  int score;
} Game;

void initGame(Game *game) {
  game->state = STATE_MENU;

  game->playerHealth = 3;
  game->player = (Rectangle){
      (SCREEN_WIDTH - PLAYER_SIZE) / 2.0f,
      (SCREEN_HEIGHT - PLAYER_SIZE) / 2.0f,
      PLAYER_SIZE,
      PLAYER_SIZE,
  };
  game->playerColor = RED;

  game->camera = (Camera2D){
      {SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f},
      {game->player.x + PLAYER_SIZE / 2.0f,
       game->player.y + PLAYER_SIZE / 2.0f},
      0.0f,
      1.0f,
  };

  game->ballSpawnTimer = BALL_SPAWN_INTERVAL;

  for (int i = 0; i < MAX_BALLS; ++i) {
    game->balls[i] = (Circle){{0.0f, 0.0f}, 50.0f, BLACK, false};
  }

  game->activeBallCnt = 0;
  game->score = 0;
}

void updateMenu(GameState *state) {
  if (IsKeyPressed(KEY_ENTER))
    *state = STATE_PLAYING;
}

void updateGamePlay(Game *game, float dt) {
  if (IsKeyPressed(KEY_P))
    game->state = STATE_PAUSED;

  if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
    game->player.x += (dt * PLAYER_SPEED);
  }
  if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
    game->player.x -= (dt * PLAYER_SPEED);
  }
  if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) {
    game->player.y -= (dt * PLAYER_SPEED);
  }
  if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) {
    game->player.y += (dt * PLAYER_SPEED);
  }

  // clamp
  game->camera.target = (Vector2){game->player.x + game->player.width / 2.0f,
                                  game->player.y + game->player.height / 2.0f};

  game->ballSpawnTimer -= dt;
  // Update: spawn balls
  if (game->ballSpawnTimer <= 0) {
    int i = 0;
    while (i < MAX_BALLS && game->balls[i].active)
      i += 1;
    if (i < MAX_BALLS) {
      game->balls[i].center.x = GetRandomValue(0, WORLD_WIDTH);
      game->balls[i].center.y = 0;
      game->balls[i].active = 1;
      game->ballSpawnTimer = BALL_SPAWN_INTERVAL;
    }
  }

  // Update: active ball position
  for (int i = 0; i < MAX_BALLS; ++i) {
    Circle *ball = &game->balls[i];
    if (ball->active) {
      ball->center.y += (dt * BALL_SPEED);
      if (ball->center.y >= WORLD_HEIGHT) {
        game->score++;
        ball->active = 0;
      }
    }
  }
  game->activeBallCnt = 0;
  bool hitThisFrame = false;

  for (int i = 0; i < MAX_BALLS; ++i) {
    Circle *ball = &game->balls[i];

    if (!ball->active)
      continue;

    game->activeBallCnt += 1;

    if (CheckCollisionCircleRec(ball->center, ball->radius, game->player)) {
      ball->active = false;
      game->playerHealth -= 1;
      hitThisFrame = true;
    }
  }

  game->playerColor = hitThisFrame ? BLACK : RED;

  if (game->playerHealth <= 0)
    game->state = STATE_GAME_OVER;
}

void updatePaused(GameState *state) {
  if (IsKeyPressed(KEY_P))
    *state = STATE_PLAYING;

  if (IsKeyPressed(KEY_ENTER))
    *state = STATE_PLAYING;
}

void updateGameOver(Game *game) {
  if (IsKeyPressed(KEY_ENTER))
    initGame(game);
}
void drawGamePlay(Game *game) {
  BeginMode2D(game->camera);
  DrawRectangleLines(0, 0, WORLD_WIDTH, WORLD_HEIGHT, SKYBLUE);

  for (int x = 0; x <= WORLD_WIDTH; x += GRID_SIZE) {
    DrawLine(x, 0, x, WORLD_HEIGHT, SKYBLUE);
  }

  for (int y = 0; y <= WORLD_HEIGHT; y += GRID_SIZE) {
    DrawLine(0, y, WORLD_WIDTH, y, SKYBLUE);
  }

  for (int i = 0; i < MAX_BALLS; ++i) {
    Circle *ball = &game->balls[i];
    if (ball->active)
      DrawCircleV(ball->center, ball->radius, ball->color);
  }

  DrawRectangleRec(game->player, game->playerColor);
  EndMode2D();
}

void drawScoreBoard(Game *game) {
  DrawRectangle(20, 20, 260, 100, Fade(BLACK, 0.5f));
  DrawRectangleLines(20, 20, 260, 100, WHITE);

  DrawText(TextFormat("SCORE: %d", game->score), 40, 40, 24, WHITE);
  DrawText(TextFormat("HEALTH: %d", game->playerHealth), 40, 75, 24, WHITE);
}

void drawDebug(Game *game) {
  // debug
  DrawRectangleLines(SCREEN_WIDTH - 350, 10, 200, 200, RED);
  DrawText(TextFormat(">> FPS: %d", GetFPS()), SCREEN_WIDTH - 340, 40, 16, RED);
  DrawText(TextFormat(">> player: %.1f %.1f", game->player.x, game->player.y),
           SCREEN_WIDTH - 340, 65, 16, RED);
  DrawText(TextFormat(">> cam: %.1f %.1f", game->camera.target.x,
                      game->camera.target.y),
           SCREEN_WIDTH - 340, 90, 16, RED);
  DrawText(TextFormat(">> active count: %d", game->activeBallCnt),
           SCREEN_WIDTH - 340, 115, 16, RED);
  DrawText(TextFormat(">> spawn timer: %f", game->ballSpawnTimer),
           SCREEN_WIDTH - 340, 140, 16, RED);
}

int main() {
  const char windowTitle[] = "DodgeFall";

  Game game;
  initGame(&game);
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, windowTitle);
  SetTargetFPS(60);

  while (!WindowShouldClose()) {
    float dt = GetFrameTime();

    // Update
    switch (game.state) {
    case STATE_MENU:
      updateMenu(&game.state);
      break;
    case STATE_PLAYING:
      updateGamePlay(&game, dt);
      break;
    case STATE_PAUSED:
      updatePaused(&game.state);
      break;
    case STATE_GAME_OVER:
      updateGameOver(&game);
      break;
    default:
      printf("UNHANDLED STATE ERROR");
    }

    BeginDrawing();
    ClearBackground(DARKGRAY);

    // Draw
    switch (game.state) {
    case STATE_MENU:
      DrawText("PRESS ENTER TO START", 500, 400, 40, WHITE);
      break;

    case STATE_PLAYING:
      drawGamePlay(&game);
      drawScoreBoard(&game);
      drawDebug(&game);
      break;

    case STATE_PAUSED:
      DrawText("PAUSED", 700, 400, 40, WHITE);
      break;

    case STATE_GAME_OVER:
      DrawText("GAME OVER", 650, 400, 40, WHITE);
      DrawText(TextFormat("SCORE %d", game.score), 670, 460, 40, RED);
      break;

    default:
      printf("UNHANDLED STATE ERROR");
    }

    EndDrawing();
  }

  CloseWindow();

  return 0;
}

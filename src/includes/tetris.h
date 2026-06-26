#ifndef TETRIS_H

#define TETRIS_H
#define FIELD_WIDTH 10
#define FIELD_HEIGHT 20
#define NEXT_FIELD_SIZE 4
#define FIGURE_SIZE 4
#define SCORE_BONUS_TIME 3000

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>

typedef enum {
  FIGURE_I,
  FIGURE_O,
  FIGURE_T,
  FIGURE_S,
  FIGURE_Z,
  FIGURE_J,
  FIGURE_L
} FigureType_t;

typedef enum {
  START_SCREEN,
  SPAWNING,
  MOVING,
  SHIFTING,
  PAUSE_STATE,
  GAME_OVER,
  EXIT_STATE
} GameState_t;

typedef enum {
  Start,
  Pause,
  Terminate,
  Left,
  Right,
  Up,
  Down,
  Action
} UserAction_t;

typedef struct {
  int** field;
  int** next;
  int score;
  int high_score;
  int level;
  int speed;
  int pause;
} GameInfo_t;

typedef struct {
  FigureType_t type;
  int x, y;
  int rotation;
  int shape[FIGURE_SIZE][FIGURE_SIZE];
} Figure_t;

typedef struct {
  int bonus_points;
  struct timeval bonus_time;
  bool show_bonus;
} ScoreBonus_t;

typedef struct {
  GameState_t current_state;
  GameInfo_t game_info;
  Figure_t current_figure;
  Figure_t next_figure_data;
  bool game_running;
  bool is_new_record;
  struct timeval last_fall_time;
  ScoreBonus_t score_bonus;
} Game_t;

extern Game_t* game;
extern int (*figures[7])[4][4];

bool init_game();
void free_game();
int** create_field(int width, int height);
void clear_field(int** field, int width, int height);
void free_field(int** field, int height);
void userInput(UserAction_t action, bool hold);
GameInfo_t updateCurrentState();
long get_time_diff_ms(struct timeval start, struct timeval end);

void init_figure(Figure_t* figure, FigureType_t type);
void spawn_new_figure();
void place_figure_on_field(const Figure_t* figure, int** field);
void generate_next_figure();
void move_figure(Figure_t* figure, int dx, int dy);
void copy_figure(const Figure_t* src, Figure_t* dest);
void rotate_figure(Figure_t* figure);
FigureType_t get_random_figure();
bool is_figure_colliding(const Figure_t* figure, int** field, int dx, int dy);
bool is_figure_at_top();
bool can_rotate_figure(const Figure_t* figure, int** field);

int clear_lines(int** field);
int calculate_score(int lines_cleared);
void update_level();
int get_fall_delay();
void get_score_bonus(int bonus_points);
int load_high_score();
void save_high_score(int score);

#endif
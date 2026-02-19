#include "model.h"

void init() {
  game_t *status = get_status(0);
  if (status->pause == 0 || status->pause == 3) {
    status->game_field = constructor_of_field(10, 20);
    status->now = constructor_of_brick_t();
    status->next = constructor_of_brick_t();
    status->next.texture =
        get_texture(status->next.size, status->next.block_text);
    put(status->now, &status->game_field, 1, status->pause);
    status->score = 0;
    status->speed = 30000;
    status->pause = 1;
    status->level = 0;
    status->high_score = get_high_score();
  }
}

game_t *get_status(int pause) {
  static game_t status;
  clock_t time_req = clock();
  int stop = 0;
  status.speed = 300000 - status.level * 600;
  if ((time_req - status.time) > (status.speed) && status.pause == 1 &&
      pause == 1) {
    stop =
        move_block(&status.now, &status.next, &status.game_field, status.pause,
                   &status.score, &status.level, &status.high_score);
    status.time = time_req;
  }
  if (stop == 3) {
    status.pause = 3;
    terminate();
  }
  return &status;
}

void get_model(GameInfo_t *model) {
  game_t status = *get_status(1);
  model->score = 0;
  model->field = status.game_field.game_field;
  model->level = status.level;
  model->pause = status.pause;
  model->speed = status.speed;
  model->high_score = status.high_score;
  model->next = status.next.texture;
  model->score = status.score;
}
int move_right() {
  int flag = 0;
  game_t *status = get_status(1);
  if (status->pause == 1) {
    rotate_dir(&status->now.x_vector, &status->now.y_vector, -3.14 / 2);
    flag = move_block(&status->now, &status->next, &status->game_field,
                      status->pause, &status->score, &status->level,
                      &status->high_score);
    rotate_dir(&status->now.x_vector, &status->now.y_vector, 3.14 / 2);
  }
  return flag;
}
int move_left() {
  int flag = 0;
  game_t *status = get_status(1);
  if (status->pause == 1) {
    rotate_dir(&status->now.x_vector, &status->now.y_vector, 3.14 / 2);
    flag = move_block(&status->now, &status->next, &status->game_field,
                      status->pause, &status->score, &status->level,
                      &status->high_score);

    rotate_dir(&status->now.x_vector, &status->now.y_vector, -3.14 / 2);
  }
  return flag;
}

int rotate() {
  int flag = 0;
  game_t *status = get_status(1);
  if (status->pause == 1) {
    put(status->now, &status->game_field, 0, status->pause);
    flag = rotate_protected(&status->now, status->game_field, status->pause);
    put(status->now, &status->game_field, 1, status->pause);
  }
  return flag;
}
void pause_game() {
  game_t *status = get_status(0);

  int change_flag = 1;
  if (status->pause == 1 && change_flag && status->pause != 3) {
    status->pause = 2;
    change_flag = 0;
  }
  if (status->pause == 2 && change_flag && status->pause != 3) {
    status->pause = 1;
    change_flag = 0;
  }
}
void save_high_score(int high_score) {
  FILE *f = fopen("high_score.txt", "w");
  fprintf(f, "%d", high_score);
  fclose(f);
}
void terminate() {
  game_t *status = get_status(0);
  clear_memory(status->next.texture, (status->next.size + 1));
  clear_memory(status->game_field.game_field, status->game_field.y_size);
  save_high_score(status->high_score);
  status->next.texture = NULL;
  status->game_field.game_field = NULL;
  status->pause = 3;
}
void fall() {
  game_t *status = get_status(0);
  while (status->game_field.game_field != NULL &&
         move_block(&status->now, &status->next, &status->game_field,
                    status->pause, &status->score, &status->level,
                    &status->high_score) == 0)

  {
  }
}
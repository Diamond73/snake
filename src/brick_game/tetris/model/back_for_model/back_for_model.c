#include "back_for_model.h"
void block_get(int num, int *size, int *block_text, int *pos) {
  switch (num) {
    case 0:
      *size = 2;
      *block_text = O_BLOCK;
      *pos = 5;
      break;
    case 1:
      *size = 4;
      *block_text = I_BLOCK;
      *pos = 3;
      break;
    case 2:
      *size = 3;
      *block_text = S_BLOCK;
      *pos = 5;
      break;
    case 3:
      *size = 3;
      *block_text = J_BLOCK;
      *pos = 5;
      break;
    case 4:
      *size = 3;
      *block_text = L_BLOCK;
      *pos = 5;
      break;
    case 5:
      *size = 3;
      *block_text = Z_BLOCK;
      *pos = 5;
      break;
    case 6:
      *size = 3;
      *block_text = T_BLOCK;
      *pos = 5;
      break;
  }
}
int **get_texture(int size, int texture_num) {
  int **texture = NULL;
  texture = (int **)malloc((size + 1) * sizeof(int *));
  texture[0] = (int *)malloc(size * sizeof(int));
  texture[0][0] = size;
  for (int i = 1; i < size + 1; i++) {
    texture[i] = (int *)malloc(size * sizeof(int));
    for (int j = 0; j < size; j++) {
      int pos = j + (i - 1) * (size);
      texture[i][j] = (texture_num >> pos) & 1;
    }
  }
  return texture;
}

field_t constructor_of_field(int x_size, int y_size) {
  field_t space;
  x_size += 2;
  y_size += 2;
  space.x_size = x_size;
  space.y_size = (y_size);
  space.game_field = (int **)malloc(y_size * sizeof(int *));
  for (int i = 0; i < y_size; i++) {
    space.game_field[i] = (int *)malloc(x_size * sizeof(int));
    for (int j = 0; j < x_size; j++) {
      if (((j == 0 || j == x_size - 1) && i != y_size - 1 && i != 0) ||
          i == y_size - 1)
        space.game_field[i][j] = 1;
      else
        space.game_field[i][j] = 0;
    }
  }
  space.game_field[0][0] = x_size;
  space.game_field[0][1] = y_size;

  return space;
}

brick_t constructor_of_brick_t() {
  int S_num = rand() % 7;

  brick_t block;
  block_get(S_num, &block.size, &block.block_text, &block.x_coor);

  block.y_coor = 0;
  block.x_vector = 0;
  block.y_vector = 1;
  return block;
}

int eyes(brick_t block, field_t game_field) {
  int stop = 0;
  for (int i = 0; i < block.size && stop == 0; i++) {
    for (int j = 0; j < block.size && stop == 0; j++) {
      int pos = j + i * (block.size);
      int bit = get_bit(pos, block.block_text);
      if (bit && game_field.game_field[block.y_coor + i][block.x_coor + j]) {
        stop = 1;
      }
    }
  }
  return stop;
}
void clear_row(field_t *game_field, int y_coor) {
  for (int i = 1; i < game_field->x_size - 1; i++) {
    game_field->game_field[y_coor][i] = 0;
  }
}
void rotate_dir(int *x_dir_old, int *y_dir_old, double angle) {
  int x_dir = *x_dir_old;
  int y_dir = *y_dir_old;
  *x_dir_old = (int)round(x_dir * cos(angle) - y_dir * sin(angle));
  *y_dir_old = (int)round(x_dir * sin(angle) + y_dir * cos(angle));
}
void move_up_row(field_t *game_field, int pos) {
  for (int i = pos; i > 1; i--) {
    int *ptr = NULL;
    ptr = game_field->game_field[i];
    game_field->game_field[i] = game_field->game_field[i - 1];
    game_field->game_field[i - 1] = ptr;
  }
}
int vanish_rows(field_t *game_field, brick_t block) {
  int num = 0;
  for (int i = block.y_coor; i < game_field->y_size - 1; i++) {
    int stop = 1;
    for (int j = 0; j < game_field->x_size && stop; j++) {
      stop *= game_field->game_field[i][j];
    }

    if (stop == 1) {
      clear_row(game_field, i);
      move_up_row(game_field, i);
      num++;
    }
  }

  return num;
}
int get_score(int num) {
  switch (num) {
    case 1:
      num = 100;
      break;
    case 2:
      num = 300;
      break;
    case 3:
      num = 700;
      break;
    case 4:
      num = 1500;
      break;
    default:
      break;
  }

  return num;
}
int get_level(int score) {
  int level = (score) / 600;
  return level;
}
int cheak_end(field_t space, int stop) {
  for (int i = 0; i < space.x_size && stop != 2; i++) {
    if (space.game_field[0][i] == 1) {
      stop = 3;
    }
  }
  return stop;
}
void clear_memory(int **texture, int size) {
  if (texture != NULL) {
    for (int i = 0; i < size; i++) {
      free(texture[i]);
    }

    free(texture);
  }
}

int move_block(brick_t *block, brick_t *new_block, field_t *space, int pause,
               int *score, int *level, int *high_score) {
  put(*block, space, 0, pause);
  block->x_coor = block->x_coor + block->x_vector;
  block->y_coor = block->y_coor + block->y_vector;
  int stop = eyes(*block, *space);

  if (stop || pause == 2) {
    block->x_coor = block->x_coor - block->x_vector;
    block->y_coor = block->y_coor - block->y_vector;
  }
  put(*block, space, 1, pause);
  if (stop && block->x_vector == 0 && (pause) == 1) {
    clear_memory(new_block->texture, (new_block->size + 1));
    *block = *new_block;
    *new_block = constructor_of_brick_t();
    new_block->texture = get_texture(new_block->size, new_block->block_text);
    int num = vanish_rows(space, *block);
    *score = get_score(num) + *score;
    *level = get_level(*score);
    stop = cheak_end(*space, stop);

    if (*score > *high_score) *high_score = *score;
  }
  return stop;
}

void put(brick_t block, field_t *game_field, int live_or_dead, int pause) {
  for (int i = 0; i < block.size && pause == 1; i++) {
    for (int j = 0; j < block.size; j++) {
      int pos = j + i * (block.size);
      int bit = get_bit(pos, block.block_text);
      if (bit && block.x_coor + j != 0 &&
          block.x_coor + j != game_field->x_size) {
        game_field->game_field[block.y_coor + i][block.x_coor + j] =
            bit * live_or_dead;
      }
    }
  }
}

int get_bit(int pos, int num) { return ((num >> pos) & 1); }
int set_bit(int pos, int num, int value) {
  if (value == 1) {
    num |= (1 << pos);
  } else {
    num &= ~(1 << pos);
  }
  return num;
}
int rotate_blocks(int shape, int size) {
  int n = 0;
  int m = size - 1;
  int result = 0;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      int pos_old = j + i * (size);
      int pos = m + n * (size);
      result = set_bit(pos, result, get_bit(pos_old, shape));
      n++;
    }
    m--;
    n = 0;
  }
  return result;
}
int rotate_protected(brick_t *block, field_t game_field, int pause) {
  int shape = block->block_text;
  block->block_text = rotate_blocks(block->block_text, block->size);
  int stop = eyes(*block, game_field);
  if (stop || pause == 2) block->block_text = shape;
  return stop;
}

int get_high_score() {
  FILE *f = fopen("high_score.txt", "r");
  int high_score = 0;
  int flag = 1;
  if (f != NULL) {
    flag = fscanf(f, "%d", &high_score);
    fclose(f);
  }
  if (!flag) {
    high_score = 0;
  }
  return high_score;
}
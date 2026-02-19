#ifndef BACK_FOR_MODEL_H
#define BACK_FOR_MODEL_H
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

// Tetromino blocks as numeric representations
#define I_BLOCK 240  ///< I-shaped block (long)
#define J_BLOCK 30   ///< J-shaped block
#define L_BLOCK 57   ///< L-shaped block
#define O_BLOCK 15   ///< O-shaped block (square)
#define S_BLOCK 51   ///< S-shaped block
#define Z_BLOCK 60   ///< Z-shaped block
#define T_BLOCK 58   ///< T-shaped block

/**
 * @brief Structure describing a block (tetromino) on the game field
 */
typedef struct brick {
  int block_text;  ///< Block texture (shape)
  int x_vector;    ///< Movement direction on X axis
  int y_vector;    ///< Movement direction on Y axis
  int size;        ///< Block size (in cells)
  int x_coor;      ///< X coordinate of the block
  int y_coor;      ///< Y coordinate of the block
  int **texture;   ///< 2D array representing block texture
} brick_t;

/**
 * @brief Structure describing the game field
 */
typedef struct field {
  int **game_field;  ///< 2D array representing the field
  int x_size;        ///< Field width
  int y_size;        ///< Field height
} field_t;

/**
 * @brief Gets block parameters by its number
 * @param num Block number identifier
 * @param[out] size Pointer to store block size
 * @param[out] block_text Pointer to store block texture
 * @param[out] pos Pointer to store position (may be unused)
 */
void block_get(int num, int *size, int *block_text, int *pos);

/**
 * @brief Returns block texture as a matrix
 * @param size Size of the block
 * @param texture_num Texture identifier
 * @return Dynamically allocated 2D array representing the texture
 */
int **get_texture(int size, int texture_num);

/**
 * @brief Creates and initializes a new game field
 * @param x_size Width of the field
 * @param y_size Height of the field
 * @return Initialized field_t structure
 */
field_t constructor_of_field(int x_size, int y_size);

/**
 * @brief Moves a block on the game field
 * @param[in,out] block Pointer to current block
 * @param[in] new_block Pointer to new block position
 * @param[in,out] space Pointer to game field
 * @param pause Pause flag (1 if game is paused)
 * @param[out] score Pointer to store updated score
 * @param[out] level Pointer to store updated level
 * @param[out] high_score Pointer to store updated high score
 * @return 1 if movement was successful, 0 otherwise
 */
int move_block(brick_t *block, brick_t *new_block, field_t *space, int pause,
               int *score, int *level, int *high_score);

/**
 * @brief Rotates movement direction vector
 * @param[in,out] x_dir_old Pointer to X component of direction
 * @param[in,out] y_dir_old Pointer to Y component of direction
 * @param angle Rotation angle in degrees
 */
void rotate_dir(int *x_dir_old, int *y_dir_old, double angle);

/**
 * @brief Places or removes a block from the game field
 * @param block Block to place/remove
 * @param[in,out] game_field Pointer to game field
 * @param live_or_dead 1 to place block, 0 to remove
 * @param pause Pause flag (1 if game is paused)
 */
void put(brick_t block, field_t *game_field, int live_or_dead, int pause);

/**
 * @brief Checks if block can be placed at current position
 * @param block Block to check
 * @param game_field Game field
 * @param stop Stop flag (1 if block should stop)
 * @return 1 if block can stop, 0 otherwise
 */
int eyes(brick_t block, field_t game_field);

/**
 * @brief Creates a new block with random parameters
 * @return Initialized brick_t structure
 */
brick_t constructor_of_brick_t();

/**
 * @brief Gets the value of a specific bit in a number
 * @param pos Bit position (0-based)
 * @param num Number to check
 * @return Bit value (0 or 1)
 */
int get_bit(int pos, int num);

/**
 * @brief Sets a specific bit in a number
 * @param pos Bit position (0-based)
 * @param num Original number
 * @param value Bit value to set (0 or 1)
 * @return Modified number
 */
int set_bit(int pos, int num, int value);

/**
 * @brief Rotates a block's shape
 * @param shape Original shape identifier
 * @param size Size of the block
 * @return New shape identifier after rotation
 */
int rotate_block(int shape, int size);

/**
 * @brief Performs a safe block rotation with collision checking
 * @param[in,out] block Pointer to block to rotate
 * @param game_field Game field for collision detection
 * @param pause Pause flag (1 if game is paused)
 */
int rotate_protected(brick_t *block, field_t game_field, int pause);

/**
 * @brief Removes completed rows from the game field
 * @param[in,out] game_field Pointer to game field
 * @param block Current block
 * @return Number of rows removed
 */
int vanish_rows(field_t *game_field, brick_t block);

/**
 * @brief Shifts rows down after row removal
 * @param[in,out] game_field Pointer to game field
 * @param pos Starting row position for shifting
 */
void move_up_row(field_t *game_field, int pos);

/**
 * @brief Calculates score based on number of removed rows
 * @param num Number of rows removed
 * @return Score points earned
 */
int get_score(int num);

/**
 * @brief Determines current game level based on score
 * @param score Current game score
 * @return Current level
 */
int get_level(int score);

/**
 * @brief Checks if game has ended
 * @param space Game field
 * @param stop Stop flag
 * @return 1 if game should end, 0 otherwise
 */
int check_end(field_t space, int stop);

/**
 * @brief Reads high score from high_score.txt file
 * @return Current high score value
 */
int get_high_score();

/**
 * @brief Frees memory allocated for
 * @param texture Pointer to texture array
 * @param size Size of the texture
 */
void clear_memory(int **texture, int size);

#endif  // BACK_FOR_MODEL_H
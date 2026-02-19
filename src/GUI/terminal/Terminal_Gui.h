/** @defgroup PrintFunctions Interface rendering functions
 *  @{
 */

/**
 * @brief Renders the game field
 * @param field 2D array representing the field
 * @param pause Pause flag (0 - game running, 1 - paused)
 */
void print_field(int** field);

/**
 * @brief Renders pause status
 * @param pause Pause flag (0 - game running, 1 - paused)
 */
void print_pause();

/**
 * @brief Renders control hints
 */
void print_control(void);

/**
 * @brief Renders current level and score
 * @param level Current level
 * @param score Current score
 */
void print_score_level(int level, int score);

/**
 * @brief Renders start screen
 * @param pause Pause flag (0 - game running, 1 - paused)
 * @param field 2D array representing the field
 */
void start_screen();

/**
 * @brief Renders next figure preview
 * @param next 2D array representing the next figure
 * @param pause Pause flag (0 - game running, 1 - paused)
 */
void print_next(int** next);

/**
 * @brief Renders game over screen
 * @param pause Pause flag (0 - game running, 1 - paused)
 * @param field 2D array representing the field
 */
void print_end();
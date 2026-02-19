#ifndef POINT_H
#define POINT_H

/**
 * @file Point.h
 * @brief Represents a 2D point with integer coordinates
 */

/**
 * @struct Point
 * @brief A simple structure representing a point in 2D Cartesian space
 *
 * This structure provides basic functionality for storing and comparing
 * two-dimensional points with integer coordinates.
 *
 * @var Point::x
 * The X-coordinate of the point
 *
 * @var Point::y
 * The Y-coordinate of the point
 */
typedef struct Point {
  int x;  ///< X-coordinate (horizontal axis)
  int y;  ///< Y-coordinate (vertical axis)

  /**
   * @brief Equality comparison operator
   * @param other Reference to another Point object to compare with
   * @return true if both X and Y coordinates are equal, false otherwise
   */
  bool operator==(const Point& other) const {
    return x == other.x && y == other.y;
  }
} t_Point;

#endif  // POINT_H

#pragma once
#include "raylib.h"

typedef Vector2 V;

/*
 * Circular buffer that overwrites old values when it reaches its capacity.
 * Should not be interacted directly, use Ring functions.
 *
 * See: https://en.wikipedia.org/wiki/Circular_buffer
 */
typedef struct {
  V *data;
  int head;
  int tail;
  int capacity;
} Ring;

/*
 * Initializes a new ring with the given capacity.
 * The caller is responsible for freeing the ring with RingFree.
 */
Ring RingNew(int capacity);

/*
 * Fills the ring with the given value.
 *
 * Args:
 * - Ring *ring: The ring to fill.
 * - V value: The value to fill the ring with.
 */
void RingFill(Ring *ring, V value);

/*
 * Frees the memory used by the ring.
 * After calling this function, the ring should not be used.
 *
 * Args:
 * - Ring *ring: The ring to free.
 */
void RingFree(Ring *ring);

/*
 * Gets the length of the ring (number of elements currently stored in it).
 *
 * Args:
 * - Ring *ring: The ring to get the length of.
 */
int RingLength(const Ring *ring);

/*
 * Gets the value at the given index in the ring.
 *
 * Args:
 * - Ring *ring: The ring to get the value from.
 * - int index: The index of the value to get. Can be negative to count from
 *   the end of the ring.
 *
 * Returns:
 * - T: The value at the given index in the ring.
 */
V RingAt(const Ring *ring, int index);

/*
 * Appends a value to the end of the ring. If the ring is full, the oldest value
 * is overwritten.
 *
 * Args:
 * - Ring *ring: The ring to append to.
 * - V value: The value to append.
 */
void RingAppend(Ring *ring, V value);

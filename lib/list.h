#pragma once
#include "types.h"

/*
 * Resizable array that dinamically grows as elements are added to it.
 * Should not be interacted directly, use List functions.
 *
 * See: https://en.wikipedia.org/wiki/Dynamic_array
 */
typedef struct {
  T *data;
  int length;
  int capacity;
} List;

/*
 * Initializes a new list.
 * The caller is responsible for freeing the list with ListFree.
 */
List ListNew(void);

/*
 * Initializes a new list from an array.
 * The caller is responsible for freeing the list with ListFree.
 *
 * Args:
 * - T *array: The array to initialize the list from. The list will take
 * ownership of the array, so it should not be used after calling this function.
 * - int length: The length of the array.
 */
List ListFromArray(T *array, int length);

/*
 * Frees the memory used by the list.
 * After calling this function, the list should not be used.
 *
 * Args:
 * - List *list: The list to free.
 */
void ListFree(List *list);

/*
 * Gets the length of the list.
 *
 * Args:
 * - List *list: The list to get the length of.
 */
int ListLength(const List *list);

/*
 * Appends a value to the end of the list.
 *
 * Args:
 * - List *list: The list to append to.
 * - T value: The value to append.
 */
void ListAppend(List *list, T value);

/*
 * Pops a value from the end of the list and returns it.
 * If the list is empty, the program will exit with an error.
 *
 * Args:
 * - List *list: The list to pop from.
 *
 * Returns:
 * - T: The value that was popped from the list.
 */
T ListPop(List *list);

/*
 * Gets the value at the specified index in the list.
 * If the index is out of bounds, the program will exit with an error.
 *
 * Args:
 * - List *list: The list to get the value from.
 * - int index: The index of the value to get. Negative indices count from the
 * end of the list.
 */
T ListAt(const List *list, int index);

/*
 * Gets a pointer to the value at the specified index in the list.
 * If the index is out of bounds, the program will exit with an error.
 *
 * Args:
 * - List *list: The list to get the value from.
 * - int index: The index of the value to get. Negative indices count from the
 *
 * Returns:
 * - T*: A pointer to the value at the specified index in the list.
 */
T *ListGet(const List *list, int index);

/*
 * Removes the value at the specified index in the list.
 * If the index is out of bounds, the program will exit with an error.
 *
 * Args:
 * - List *list: The list to remove the value from.
 * - int index: The index of the value to remove. Negative indices count from
 * the end of the list.
 */
void ListRemoveAt(List *list, int index);

/*
 * Inserts a value at the specified index in the list.
 * If the index is out of bounds, the program will exit with an error.
 *
 * Args:
 * - List *list: The list to insert the value into.
 * - T value: The value to insert.
 * - int index: The index to insert the value at. Negative indices count from
 * the end of the list.
 */
void ListInsertAt(List *list, T value, int index);

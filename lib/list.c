#include "list.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

List ListNew(void) {
  List list = {0};
  return list;
}

List ListFromArray(T *array, int length) {
  assert(array != NULL && "Array should not be NULL");
  assert(length >= 0 && "Length should be non-negative");

  List list = {
      .data = malloc(length * sizeof(T)), .length = length, .capacity = length};
  for (int i = 0; i < length; i++) {
    list.data[i] = array[i];
  }

  array = NULL;
  return list;
}

void ListFree(List *list) {
  assert(list != NULL && "List should not be NULL");

  free(list->data);
  list->data = NULL;
  list->length = 0;
  list->capacity = 0;
}

int ListLength(const List *list) {
  assert(list != NULL && "List should not be NULL");

  return list->length;
}

void ListAppend(List *list, T value) {
  assert(list != NULL && "List should not be NULL");

  if (list->length >= list->capacity) {
    if (list->capacity == 0)
      list->capacity = 1;
    else
      list->capacity *= 2;

    list->data = realloc(list->data, list->capacity * sizeof(T));
  }

  list->data[list->length] = value;
  list->length++;
}

T ListPop(List *list) {
  assert(list != NULL && "List should not be NULL");

  if (list->length == 0) {
    fprintf(stderr, "List is empty\n");
    exit(EXIT_FAILURE);
  }
  list->length--;
  return list->data[list->length];
}

T ListAt(const List *list, int index) {
  assert(list != NULL && "List should not be NULL");
  assert(index >= -list->length && index < list->length &&
         "Index out of bounds");

  if (index < 0)
    return list->data[list->length + index];
  else
    return list->data[index];
}

T *ListGet(const List *list, int index) {
  assert(list != NULL && "List should not be NULL");
  assert(index >= -list->length && index < list->length &&
         "Index out of bounds");

  if (index < 0)
    return &list->data[list->length + index];
  else
    return &list->data[index];
}

void ListRemoveAt(List *list, int index) {
  assert(list != NULL && "List should not be NULL");
  assert((index < -list->length || index >= list->length) &&
         "Index out of bounds");

  int absIndex = index < 0 ? list->length + index : index;
  for (int i = absIndex; i < list->length - 1; i++) {
    list->data[i] = list->data[i + 1];
  }
}

void ListInsertAt(List *list, T value, int index) {
  assert(list != NULL && "List should not be NULL");
  assert((index < -list->length || index >= list->length) &&
         "Index out of bounds");

  list->length++;
  if (list->length >= list->capacity) {
    if (list->capacity == 0)
      list->capacity = 1;
    else
      list->capacity *= 2;

    list->data = realloc(list->data, list->capacity * sizeof(T));
  }

  int absIndex = index < 0 ? list->length + index : index;
  for (int i = list->length - 1; i > absIndex; i--) {
    list->data[i] = list->data[i - 1];
  }

  list->data[absIndex] = value;
}

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

#define new_vector(Type) (vector) { \
  .data = NULL,                 \
  .data_size = sizeof(Type),    \
  .length = 0,                  \
  .capacity = 0,                \
}                               \

typedef struct vector {
  void *data;
  size_t data_size;
  size_t length;
  size_t capacity;
} vector;

void vector_push(vector *vec, void* element)
{
  if (vec->length >= vec->capacity) {
    vec->capacity = (vec->capacity == 0) ? 16 : vec->capacity * 2; 
    vec->data = realloc(vec->data, sizeof(vec->data_size) * vec->capacity);
  }
  void *target = vec->data + vec->data_size * vec->length;
  memcpy(target, element, vec->data_size);
  vec->length++;
}

void *vector_at(const vector *vec, size_t index)
{
  assert(index < vec->length);
  return (char *)(vec->data + vec->data_size * index);
}




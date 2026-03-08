#ifndef VLITE_H
#define VLITE_H

#include <stddef.h>

typedef struct {
  int dim;
  size_t count;
  size_t capacity;
  float *vectors;
} VLiteIndex;

// Lifecycle management
VLiteIndex *vlite_create(int dim, size_t initial_capacity);
void vlite_free(VLiteIndex *index);

// Data operations
int vlite_add(VLiteIndex *index, const float *vector);

// The search engine
// Returns the index (in the flat memory) of the closest index vector to `query`
int vlite_search(VLiteIndex *index, const float *query);

// Math utilities
float vlite_l2_sq(const float *a, const float *b, int dim);

#endif // !VLITE_H

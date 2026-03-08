#include "vlite.h"
#include <stdlib.h>
VLiteIndex *vlite_create(int dim, size_t initial_capacity) {
  VLiteIndex *index = malloc(sizeof(VLiteIndex));

  // if memory could not be allocated, return NULL
  if (!index)
    return NULL;

  // assign default values
  index->dim = dim;
  index->count = 0; // initially, there are no vectors in the list
  index->capacity = initial_capacity;

  // allocate memory for all capacity
  index->vectors = malloc(dim * initial_capacity * sizeof(float));
  // if the allocation failed, make sure to free the index and return NULL
  if (!index->vectors) {

    free(index);
    return NULL;
  }

  // all things went well, return the index
  return index;
}

void vlite_free(VLiteIndex *index) {
  // if there is an index, free all of it's vectors then free the struct
  if (index) {
    free(index->vectors);
    free(index);
  }
}

int vlite_add(VLiteIndex *index, const float *vector) {
  // add the new vector to the index

  // TODO: allocate more space if the index capacity is full
  // if count * dim == capacity
  if (index->count >= index->capacity) { // if capacity is full
    int new_capacity = (index->capacity == 0) ? 1 : index->capacity * 2;
    float *new_vectors =
        realloc(index->vectors, new_capacity * index->dim * sizeof(float));
    // if allocation failed, return -1
    if (new_vectors == NULL) {
      return -1;
    }

    // assign new values
    index->vectors = new_vectors;
    index->capacity = new_capacity;
  }

  // put the new vector value
  for (int i = 0; i < index->dim; i++) {
    index->vectors[index->count * index->dim + i] = vector[i];
  }

  index->count++;
  return index->count - 1;
}

// Math utility functions
float vlite_l2_sq(const float *a, const float *b, int dim) {
  float sum = 0.0f;
  // sum all the differences
  for (int i = 0; i < dim; i++) {
    float diff = a[i] - b[i];
    sum += diff * diff;
  }

  return sum;
}

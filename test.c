#include "vlite.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int tests_passed = 0;
int tests_failed = 0;

#define EXPECT_TRUE(cond)                                                      \
  do {                                                                         \
    if (!(cond)) {                                                             \
      fprintf(stderr, "FAIL: %s:%d: Expected true: %s\n", __FILE__, __LINE__,  \
              #cond);                                                          \
      tests_failed++;                                                          \
    } else {                                                                   \
      tests_passed++;                                                          \
    }                                                                          \
  } while (0)

#define EXPECT_EQ(actual, expected)                                            \
  do {                                                                         \
    long long a = (long long)(actual);                                         \
    long long e = (long long)(expected);                                       \
    if (a != e) {                                                              \
      fprintf(                                                                 \
          stderr,                                                              \
          "FAIL: %s:%d: Expected %s == %s (Actual: %lld, Expected: %lld)\n",   \
          __FILE__, __LINE__, #actual, #expected, a, e);                       \
      tests_failed++;                                                          \
    } else {                                                                   \
      tests_passed++;                                                          \
    }                                                                          \
  } while (0)

#define EXPECT_FLOAT_EQ(actual, expected)                                      \
  do {                                                                         \
    float a = (float)(actual);                                                 \
    float e = (float)(expected);                                               \
    if (fabsf(a - e) > 1e-5f) {                                                \
      fprintf(stderr,                                                          \
              "FAIL: %s:%d: Expected %s == %s (Actual: %f, Expected: %f)\n",   \
              __FILE__, __LINE__, #actual, #expected, a, e);                   \
      tests_failed++;                                                          \
    } else {                                                                   \
      tests_passed++;                                                          \
    }                                                                          \
  } while (0)

void test_creation() {
  printf("Running test_creation...\n");
  VLiteIndex *db = vlite_create(128, 100);
  EXPECT_TRUE(db != NULL);
  if (db) {
    EXPECT_EQ(db->dim, 128);
    vlite_free(db);
  }
}

void test_l2_sq() {
  printf("Running test_l2_sq...\n");

  float a1[] = {1.0f, 2.0f, 3.0f};
  float b1[] = {4.0f, 5.0f, 6.0f};
  EXPECT_FLOAT_EQ(vlite_l2_sq(a1, b1, 3), 27.0f);

  float a2[] = {0.5f, -1.2f, 3.3f};
  EXPECT_FLOAT_EQ(vlite_l2_sq(a2, a2, 3), 0.0f);

  float a3[] = {3.0f, 4.0f};
  float b3[] = {0.0f, 0.0f};
  EXPECT_FLOAT_EQ(vlite_l2_sq(a3, b3, 2), 25.0f);

  float a4[] = {0.1f, 0.2f, 0.3f, 0.4f, 0.5f};
  float b4[] = {0.5f, 0.4f, 0.3f, 0.2f, 0.1f};
  EXPECT_FLOAT_EQ(vlite_l2_sq(a4, b4, 5), 0.4f);
}

void test_add() {
  printf("Running test_add...\n");

  const int DIM = 2;
  VLiteIndex *db = vlite_create(DIM, 1);
  EXPECT_TRUE(db != NULL);
  if (!db)
    return;

  float v1[] = {0.1f, 2.2f};
  float v2[] = {3.3f, 4.4f};

  int idx1 = vlite_add(db, v1);
  int idx2 = vlite_add(db, v2);

  EXPECT_EQ(idx1, 0);
  EXPECT_EQ(idx2, 1);
  EXPECT_EQ(db->count, 2);

  if (db->count >= 2) {
    EXPECT_FLOAT_EQ(db->vectors[0], v1[0]);
    EXPECT_FLOAT_EQ(db->vectors[1], v1[1]);
    EXPECT_FLOAT_EQ(db->vectors[2], v2[0]);
    EXPECT_FLOAT_EQ(db->vectors[3], v2[1]);
  }

  const int HOW_MANY = 50;
  float v_test[] = {1.0f, 2.0f};

  for (int i = 0; i < HOW_MANY; i++) {
    vlite_add(db, v_test);
  }

  EXPECT_EQ(db->count, 52);

  if (db->count >= 52) {
    int last_idx_start = (db->count - 1) * DIM;
    EXPECT_FLOAT_EQ(db->vectors[last_idx_start], v_test[0]);
    EXPECT_FLOAT_EQ(db->vectors[last_idx_start + 1], v_test[1]);
  }

  EXPECT_TRUE(db->capacity >= db->count);

  vlite_free(db);
}

int main() {
  printf("VLite Test Suite started...\n");

  test_creation();
  test_l2_sq();
  test_add();

  printf("\n=== Test Results ===\n");
  printf("Passed: %d\n", tests_passed);
  printf("Failed: %d\n", tests_failed);

  return tests_failed > 0 ? 1 : 0;
}

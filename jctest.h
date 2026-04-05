#ifndef JCTEST_H
#define JCTEST_H

#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

#define TIMEOUT_SECONDS 5

typedef enum {
   RESULT_PASSED,
   RESULT_ASSERT_EQ_INT,
   RESULT_ASSERT_TRUE,
   RESULT_ASSERT_FALSE,
} result_t;

typedef struct {
   int line;
   result_t failure;
   union {
      struct {
         int left;
         int right;
      } assert_eq_int;
      struct {
         char *condition;
      } assert_condition;
   } as;
} test_results_t;

typedef struct {
   void (*test_ptr)(test_results_t *);
   const char *test_group;
   const char *test_name;
} test_record_t;

void default_results(test_results_t *results);
void print_failure(test_results_t *results);

#define TEST(group, name)                                                      \
   static void TEST_##group##_##name(test_results_t *_results);                \
   static test_record_t TEST_RECORD__##group##_##name                          \
       __attribute__((section(".test_records"), used, aligned(8))) = {         \
           .test_ptr = TEST_##group##_##name,                                  \
           .test_group = #group,                                               \
           .test_name = #name,                                                 \
   };                                                                          \
   static void TEST_##group##_##name(test_results_t *_results)

#define TEST_ASSERT_EQ_INT(assert_left, assert_right)                          \
   if ((int)(assert_left) != (int)(assert_right)) {                            \
      _results->line = __LINE__;                                               \
      _results->failure = RESULT_ASSERT_EQ_INT;                                \
      _results->as.assert_eq_int.left = (int)(assert_left);                    \
      _results->as.assert_eq_int.right = (int)(assert_right);                  \
      return;                                                                  \
   }

#define TEST_ASSERT_TRUE(condition_token)                                      \
   if (!(condition_token)) {                                                   \
      _results->line = __LINE__;                                               \
      _results->failure = RESULT_ASSERT_TRUE;                                  \
      _results->as.assert_condition.condition = #condition_token;              \
   }

#define TEST_ASSERT_FALSE(condition_token)                                     \
   if ((condition_token)) {                                                    \
      _results->line = __LINE__;                                               \
      _results->failure = RESULT_ASSERT_FALSE;                                 \
      _results->as.assert_condition.condition = #condition_token;              \
   }

#endif // !JCTEST_H

#include "jctest.h"

#define BOLD "\033[1m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define RESET "\033[0m"

extern test_record_t __test_records_start[];
extern test_record_t __test_records_end[];

int main() {
   int num_tests = 0;
   test_record_t *current_test = __test_records_start;
   while (current_test < __test_records_end) {
      current_test++;
      num_tests++;
   }

   printf("Running Jack's C Testing Library v0.1\n");
   printf("There are %d registered tests.\n", num_tests);
   printf("\n");

   test_results_t *results =
       mmap(NULL, sizeof(test_results_t), PROT_READ | PROT_WRITE,
            MAP_SHARED | MAP_ANONYMOUS, -1, 0);
   if (results == MAP_FAILED) {
      fprintf(stderr, "mmap failed. Exiting.");
      exit(1);
   }

   int fails = 0;
   current_test = __test_records_start;
   while (current_test < __test_records_end) {
      default_results(results);
      printf(BOLD "Group %s: %s" RESET "\n", current_test->test_group,
             current_test->test_name);

      pid_t pid = fork();

      if (pid == 0) {
         current_test->test_ptr(results);
         _exit(0);
      } else if (pid >= 0) {
         int status = 0;
         int waited = 0;
         while (waited < TIMEOUT_SECONDS) {
            pid_t result = waitpid(pid, &status, WNOHANG);
            if (result > 0)
               break;
            sleep(1);
            waited++;
         }

         if (waited >= TIMEOUT_SECONDS) {
            kill(pid, SIGKILL);
            waitpid(pid, &status, 0);
            printf(RED "Test timed out." RESET "\n");
            fails++;
         } else {
            if (results->failure != RESULT_PASSED) {
               printf(RED "Test Failed." RESET "\n");
               print_failure(results);
               fails++;
            } else {
               printf(GREEN "Test passed!" RESET "\n");
            }
         }
      } else {
         fprintf(stderr, "fork failed and test could not be run. Exiting.");
         exit(1);
      }

      printf("\n");

      current_test++;
   }

   munmap(results, sizeof(test_results_t));

   printf("Finished Running Tests.\n");
   printf(GREEN "Passed: %d\n" RESET, num_tests - fails);
   printf(RED "Failed: %d\n" RESET, fails);

   return 0;
}

void default_results(test_results_t *results) {
   results->failure = RESULT_PASSED;
   results->line = 0;
}

void print_failure(test_results_t *results) {
   printf("\tAssertion was invalid on line %d\n\n", results->line);
   switch (results->failure) {
   case RESULT_PASSED:
      return;
   case RESULT_ASSERT_EQ_INT:
      printf("\tComparison of two integers with:\n");
      printf("\tLeft: %d\n", results->as.assert_eq_int.left);
      printf("\tRight: %d\n", results->as.assert_eq_int.right);
      break;
   case RESULT_ASSERT_FALSE:
      printf("\tAsserting the following condition is false:\n");
      printf("\t%s\n", results->as.assert_condition.condition);
      break;
   case RESULT_ASSERT_TRUE:
      printf("\tAsserting the following condition is true:\n");
      printf("\t%s\n", results->as.assert_condition.condition);
      break;
   }
}

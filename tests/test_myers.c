/**
 * test_myers.c - Unit tests for Myers' algorithm
 */

#include "myers.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>

/* Test counter */
static int tests_run = 0;
static int tests_passed = 0;
static int current_test_failed = 0;

/* Color codes for output */
#define COLOR_GREEN "\x1b[32m"
#define COLOR_RED "\x1b[31m"
#define COLOR_RESET "\x1b[0m"

/* Test macros */
#define TEST(name) \
    static void name(void); \
    static void name##_wrapper(void) { \
        tests_run++; \
        current_test_failed = false; \
        printf("Running %s... ", #name); \
        name(); \
        if (!current_test_failed) { \
            tests_passed++; \
            printf(COLOR_GREEN "PASSED" COLOR_RESET "\n"); \
        } \
    } \
    static void name(void)

#define RUN_TEST(test) test##_wrapper()

#define ASSERT(condition, message) \
    do { \
        if (!(condition)) { \
            current_test_failed = true; \
            printf(COLOR_RED "FAILED" COLOR_RESET "\n"); \
            printf("  Assertion failed: %s\n", message); \
            printf("  File: %s, Line: %d\n", __FILE__, __LINE__); \
            return; \
        } \
    } while (0)

#define ASSERT_EQ(actual, expected, message) \
    ASSERT((actual) == (expected), message)


/* BASIC EXACT MATCHING */
TEST(test_single_exact_match) {
    const char *text = "hello world!";
    const char *pattern = "world";
    myers_matches_t result = myers_search(text, strlen(text), pattern, strlen(pattern));

    ASSERT_EQ(result.count, 1, "Expected 1 match");
    ASSERT_EQ(result.matches[0].position, 6, "Expected match at position 6");
    ASSERT_EQ(result.matches[0].edit_distance, 0, "Expected edit distance 0");

    myers_free_matches(&result);
}

TEST(test_multiple_matches) {
    const char *text = "computer, yep, yep";
    const char *pattern = "yep";
    myers_matches_t result = myers_search(text, strlen(text), pattern, strlen(pattern));

    ASSERT_EQ(result.count, 2, "Expected 2 matches");
    ASSERT_EQ(result.matches[0].position, 10, "Expected first match at position 10");
    ASSERT_EQ(result.matches[1].position, 15, "Expected second match at position 15");

    myers_free_matches(&result);
}

TEST(test_no_match){
    const char *text = "computer, yep, yep";
    const char *pattern = "syzygy";
    myers_matches_t result = myers_search(text, strlen(text), pattern, strlen(pattern));

    ASSERT_EQ(result.count, 0, "Expected 0 matches");

    myers_free_matches(&result);
}

TEST(test_pattern_at_text_start){
    const char *text = "pattern at start";
    const char *pattern = "pattern";
    myers_matches_t result = myers_search(text, strlen(text), pattern, strlen(pattern));

    ASSERT_EQ(result.count, 1, "Expected 1 match");
    ASSERT_EQ(result.matches[0].position, 0, "Expected match at position 0");

    myers_free_matches(&result);
}

TEST(test_pattern_at_text_end){
    const char *text = "pattern at end";
    const char *pattern = "end";
    myers_matches_t result = myers_search(text, strlen(text), pattern, strlen(pattern));

    ASSERT_EQ(result.count, 1, "Expected 1 match");
    ASSERT_EQ(result.matches[0].position, 11, "Expected match at position 11");

    myers_free_matches(&result);
}

TEST(test_full_match){
    const char *text = "complete match";
    const char *pattern = "complete match";
    myers_matches_t result = myers_search(text, strlen(text), pattern, strlen(pattern));

    ASSERT_EQ(result.count, 1, "Expected 1 match");
    ASSERT_EQ(result.matches[0].position, 0, "Expected match at position 0");

    myers_free_matches(&result);
}

TEST(test_single_character_pattern){
    const char *text = "oh noes";
    const char *pattern = "o";
    myers_matches_t result = myers_search(text, strlen(text), pattern, strlen(pattern));

    ASSERT_EQ(result.count, 2, "Expected 2 matches");
    ASSERT_EQ(result.matches[0].position, 0, "Expected first match at position 0");
    ASSERT_EQ(result.matches[1].position, 4, "Expected second match at position 4");

    myers_free_matches(&result);
}

TEST(test_pattern_repeat){
    const char *text = "AAAAA";
    const char *pattern = "AA";
    myers_matches_t result = myers_search(text, strlen(text), pattern, strlen(pattern));

    ASSERT_EQ(result.count, 4, "Expected 4 matches");
    ASSERT_EQ(result.matches[0].position, 0, "Expected first match at position 0");
    ASSERT_EQ(result.matches[1].position, 1, "Expected second match at position 2");
    ASSERT_EQ(result.matches[2].position, 2, "Expected third match at position 4");
    ASSERT_EQ(result.matches[3].position, 3, "Expected fourth match at position 6");

    myers_free_matches(&result);
}

/* EDGE CASES */
TEST(test_empty_pattern){
    const char *text = "non-empty text";
    const char *pattern = "";
    myers_matches_t result = myers_search(text, strlen(text), pattern, strlen(pattern));

    ASSERT_EQ(result.count, 0, "Expected 0 matches for empty pattern");

    myers_free_matches(&result);
}

TEST(test_empty_text){
    const char *text = "";
    const char *pattern = "non-empty pattern";
    myers_matches_t result = myers_search(text, strlen(text), pattern, strlen(pattern));

    ASSERT_EQ(result.count, 0, "Expected 0 matches for empty text");

    myers_free_matches(&result);
}

TEST(test_pattern_longer_than_text){
    const char *text = "short text";
    const char *pattern = "a very very very long pattern";
    myers_matches_t result = myers_search(text, strlen(text), pattern, strlen(pattern));

    ASSERT_EQ(result.count, 0, "Expected 0 matches when pattern is longer than text");

    myers_free_matches(&result);
}

TEST(test_null_pointers){
    myers_matches_t result = myers_search(NULL, 10, "pattern", 7);
    ASSERT_EQ(result.count, 0, "NULL text should return empty result");
    myers_free_matches(&result);

    result = myers_search("text", 10, NULL, 5);
    ASSERT_EQ(result.count, 0, "NULL pattern should return empty result");
    myers_free_matches(&result);
}

/* SPECIAL CHARACTERS */
TEST(test_case_sensitivity){
    const char *text = "Case Sensitive";
    const char *pattern = "case";
    myers_matches_t result = myers_search(text, strlen(text), pattern, strlen(pattern));

    ASSERT_EQ(result.count, 0, "Expected 0 matches for case-sensitive search");

    myers_free_matches(&result);
}

/* APPROXIMATE MATCHING */
TEST(test_approx_exact_match){
    const char *text = "hello world";
    const char *pattern = "world";
    uint64_t max_edit_distance = 2;
    myers_matches_t result = myers_search_approx(text, strlen(text), pattern, strlen(pattern), max_edit_distance);
    
    ASSERT(result.count >= 1, "Should find at least one match");
    
    // Check that we found the exact match
    bool found_exact = false;
    for (size_t i = 0; i < result.count; i++) {
        if (result.matches[i].position == 6 && result.matches[i].edit_distance == 0) {
            found_exact = true;
            break;
        }
    }
    ASSERT(found_exact, "Should find exact match with distance 0");
    
    myers_free_matches(&result);
}

TEST(test_approx_two_substitutions){
    const char *text = "Zzyzx, California";
    const char *pattern = "Zzzzz"; // 'y' and 'x' substituted with 'z'
    uint64_t max_edit_distance = 3;
    myers_matches_t result = myers_search_approx(text, strlen(text), pattern, strlen(pattern), max_edit_distance);
    
    ASSERT(result.count >= 1, "Should find at least one match");
    
    // Check that we found the approximate match
    bool found_approx = false;
    for (size_t i = 0; i < result.count; i++) {
        if (result.matches[i].position == 0 && result.matches[i].edit_distance == 2) {
            found_approx = true;
            break;
        }
    }
    ASSERT(found_approx, "Should find approximate match with distance 2");
    
    myers_free_matches(&result);
}

TEST(test_approx_no_matches_within_threshold){
    const char *text = "computer, yep, yep";
    const char *pattern = "yes";
    uint64_t max_edit_distance = 0;
    myers_matches_t result = myers_search_approx(text, strlen(text), pattern, strlen(pattern), max_edit_distance);
    
    ASSERT_EQ(result.count, 0, "Should find no matches within edit distance threshold");
    
    myers_free_matches(&result);
}

// FIND FIRST OCCURRENCE
TEST(test_find_first_exact){
    const char *text = "find the first occurrence of the pattern in this pattern-filled text";
    const char *pattern = "pattern";
    size_t position = myers_find_first(text, strlen(text), pattern, strlen(pattern));

    ASSERT_EQ(position, 33, "Expected first occurrence at position 33");
}

TEST(test_find_first_no_match){
    const char *text = "no matches here";
    const char *pattern = "naur";
    size_t position = myers_find_first(text, strlen(text), pattern, strlen(pattern));

    ASSERT_EQ(position, (size_t)-1, "Expected no match (-1)");
}

// STRESS TESTS (oh no)
TEST(test_long_pattern_in_long_text){
    const char *text = "pneumonoultramicroscopicsilicovolcanoconiosis pneumonoultramicroscopicsilicovolcanoconiosis pneumonoultramicroscopicsilicovolcanoconiosis pneumonoultramicroscopicsilicovolcanoconiosis ";
    const char *pattern = "pneumonoultramicroscopicsilicovolcanoconiosis ";
    myers_matches_t result = myers_search(text, strlen(text), pattern, strlen(pattern));

    ASSERT_EQ(result.count, 4, "Expected 3 matches in long text");

    myers_free_matches(&result);
}

TEST(test_max_pattern_length){
    char text[1025];
    char pattern[65];
    memset(text, 'A', 1024);
    text[1024] = '\0';
    memset(pattern, 'A', 64);
    pattern[64] = '\0';

    myers_matches_t result = myers_search(text, strlen(text), pattern, strlen(pattern));

    ASSERT_EQ(result.count, 961, "Expected 961 matches for max length pattern in long text");

    myers_free_matches(&result);
}

int main(void) {
    printf("=== Myers Algorithm Test Suite ===\n\n");

    // Basic exact matching
    RUN_TEST(test_single_exact_match);
    RUN_TEST(test_multiple_matches);
    RUN_TEST(test_no_match);
    RUN_TEST(test_pattern_at_text_start);
    RUN_TEST(test_pattern_at_text_end);
    RUN_TEST(test_full_match);
    RUN_TEST(test_single_character_pattern);
    RUN_TEST(test_pattern_repeat);

    // Edge cases
    RUN_TEST(test_empty_pattern);
    RUN_TEST(test_empty_text);
    RUN_TEST(test_pattern_longer_than_text);
    RUN_TEST(test_null_pointers);

    // Special characters
    RUN_TEST(test_case_sensitivity);

    // Approximate matching
    RUN_TEST(test_approx_exact_match);
    RUN_TEST(test_approx_two_substitutions);
    RUN_TEST(test_approx_no_matches_within_threshold);

    // Find first occurrence
    RUN_TEST(test_find_first_exact);
    RUN_TEST(test_find_first_no_match);

    // Stress tests
    RUN_TEST(test_long_pattern_in_long_text);
    RUN_TEST(test_max_pattern_length);

    printf("\n=== Test Summary ===\n");
    printf("Tests run: %d\n", tests_run);
    printf("Tests passed: " COLOR_GREEN "%d" COLOR_RESET "\n", tests_passed);

    if (tests_passed == tests_run) {
        printf(COLOR_GREEN "All tests passed!" COLOR_RESET "\n");
        return 0;
    } else {
        printf(COLOR_RED "Some tests failed!" COLOR_RESET "\n");
        return 1;
    }
}
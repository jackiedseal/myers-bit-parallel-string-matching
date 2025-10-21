/**
 * myers.c - Myers' Bit-Parallel String Matching Algorithm
 * 
 * Implementation of the algorithm described by Gene Myers in the 1999 paper:
 * "A Fast Bit-Vector Algorithm for Approximate String Matching Based on Dynamic Programming"
 */

#include "myers.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>

/* Internal constants */
#define INITIAL_RESULT_CAPACITY 16


/** 
* Initialize an empty result structure.
*/
static myers_matches_t myers_init_matches() {
    myers_matches_t result;
    result.matches = (myers_match_t *)malloc(INITIAL_RESULT_CAPACITY * sizeof(myers_match_t));
    result.count = 0;
    result.capacity = INITIAL_RESULT_CAPACITY;
    return result;
}


/**
* Add a match to the result structure. Reallocate memory if necessary.
*/
static bool myers_add_match(myers_matches_t *result, size_t position, uint64_t edit_distance) {
    if (result->count >= result->capacity) {
        size_t new_capacity = result->capacity * 2;
        myers_match_t *new_matches = (myers_match_t *)realloc(result->matches, new_capacity * sizeof(myers_match_t));
        if (!new_matches) {
            return false; // Memory allocation failed
        }
        result->matches = new_matches;
        result->capacity = new_capacity;
    }
    result->matches[result->count].position = position;
    result->matches[result->count].edit_distance = edit_distance;
    result->count++;
    return true;
}


/**
* Preprocess the pattern by creating bit masks for each character in the alphabet Σ.
* B[c] for character c ∈ Σ where B[c][i] = 1 if pattern[i] == c else 0.
*/
static void myers_preprocess_pattern(const char *pattern, size_t pattern_len, uint64_t B[256]) {
    for (size_t i = 0; i < 256; i++) { // 256 for all possible byte values
        B[i] = 0;
    }
    for (size_t i = 0; i < pattern_len; i++) {
        unsigned char c = (unsigned char)pattern[i];
        B[c] |= (1ULL << i); // Set the i-th bit for character c
    }
}


/**
* Search for exact matches (k=0) of pattern in text using Myers' algorithm.
*/
myers_matches_t myers_search(const char *text, size_t text_len,
                             const char *pattern, size_t pattern_len) {

    myers_matches_t result = myers_init_matches();

    // Edge case handling
    if (pattern_len == 0 || pattern_len > MYERS_MAX_PATTERN_LEN) {
        // Pattern length must be between 1 and 64 for this implementation
        return result;
    }

    if (text_len < pattern_len) {
        // No matches possible if text is shorter than pattern
        return result;
    }

    if (!text || !pattern) {
        // Invalid input
        return result;
    }

    // Preprocess the pattern
    uint64_t B[256];
    myers_preprocess_pattern(pattern, pattern_len, B);

    // Initialize bit-vectors
    uint64_t X, D0, HP, HN;
    uint64_t VN = 0; // All bits set to 0
    uint64_t VP = ~0ULL; // All bits set to 1
    uint64_t score = pattern_len; // Initial score is pattern length

    for (size_t i = 0; i < text_len; i++) {
        X = B[(unsigned char)text[i]] | VN;
        D0 = (((VP + (X & VP)) ^ VP) | X);
        HN = VP & D0;
        HP = VN | ~(VP | D0);
        X = (HP << 1);
        VN = X & D0;
        VP = (HN << 1) | ~(X | D0);
        if ((HP & (1ULL << (pattern_len - 1))) != 0) {
            score += 1;
        } else if ((HN & (1ULL << (pattern_len - 1))) != 0) {
            score -= 1;
        }

        if (score == 0) {
            // Match found at position i - pattern_len + 1
            myers_add_match(&result, i - pattern_len + 1, 0);
        }
    }
    return result;
}


/**
* Search for approximate matches (k>0) of pattern in text using Myers' algorithm. 
*/
myers_matches_t myers_search_approx(const char *text, size_t text_len,
                                    const char *pattern, size_t pattern_len,
                                    uint64_t max_edit_distance) {
    
    myers_matches_t result = myers_init_matches();

    // Edge case handling
    if (pattern_len == 0 || pattern_len > MYERS_MAX_PATTERN_LEN) {
        // Pattern length must be between 1 and 64 for this implementation
        return result;
    }

    if (text_len < pattern_len) {
        // No matches possible if text is shorter than pattern
        return result;
    }

    if (!text || !pattern) {
        // Invalid input
        return result;
    }

    // Preprocess the pattern
    uint64_t B[256];
    myers_preprocess_pattern(pattern, pattern_len, B);

    // Initialize bit-vectors
    uint64_t X, D0, HP, HN;
    uint64_t VN = 0; // All bits set to 0
    uint64_t VP = ~0ULL; // All bits set to 1
    uint64_t score = pattern_len; // Initial score is pattern length

    for (size_t i = 0; i < text_len; i++) {
        X = B[(unsigned char)text[i]] | VN;
        D0 = (((VP + (X & VP)) ^ VP) | X);
        HN = VP & D0;
        HP = VN | ~(VP | D0);
        X = (HP << 1);
        VN = X & D0;
        VP = (HN << 1) | ~(X | D0);
        if ((HP & (1ULL << (pattern_len - 1))) != 0) {
            score += 1;
        } else if ((HN & (1ULL << (pattern_len - 1))) != 0) {
            score -= 1;
        }

        if (score < max_edit_distance) {
            // Approximate match found at position i - pattern_len + 1
            myers_add_match(&result, i - pattern_len + 1, score);
        }
    }
    return result;                       
}   


/**
* Find the first exact occurrence of pattern in text.  
*/
size_t myers_find_first(const char *text, size_t text_len,
                          const char *pattern, size_t pattern_len) {
    myers_matches_t result = myers_search(text, text_len, pattern, pattern_len);

    size_t first_position = -1;
    if (result.count > 0) {
        first_position = (size_t)result.matches[0].position;
    }

    myers_free_matches(&result);
    return first_position;
}


void myers_free_matches(myers_matches_t *result) {
    if (result && result->matches) {
        free(result->matches);
        result->matches = NULL;
        result->count = 0;
        result->capacity = 0;
    }
}


/**
* Get a human-readable error message for the last operation. (Placeholder).
*/
const char *myers_get_last_error_message() {
    return "No error.";
}
/**
 * myers.h - Myers' Bit-Parallel String Matching Algorithm
 * 
 * Implementation of the algorithm described by Gene Myers in the 1999 paper:
 * "A Fast Bit-Vector Algorithm for Approximate String Matching Based on Dynamic Programming"
 */

#ifndef MYERS_H
#define MYERS_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

/**
* Structure for a single match.
 */
typedef struct {
    size_t position;  // Position of the match in the text
    int edit_distance; // Edit distance of the match (0 for exact match)
} myers_match_t;

/**
* Structure containing all matches found.
*/
typedef struct {
    myers_match_t *matches; // Array of matches
    size_t count;          // Number of matches found
    size_t capacity;       // Capacity of the matches array
} myers_matches_t;

/**
 * Search for exact matches (k=0) of pattern in text using Myers' algorithm.
 *
 * @param text The text to search within.
 * @param text_len The length of the text.
 * @param pattern The pattern to search for.
 * @param pattern_len The length of the pattefrn.
 * @return A structure containing all matches found.
 */
myers_matches_t myers_search(const char *text, size_t text_len,
                             const char *pattern, size_t pattern_len);


/** 
* Search for approximate matches of pattern (ie. within given edit distance k>0) in text using Myers' algorithm.
*
* @param text The text to search within.
* @param text_len The length of the text.
* @param pattern The pattern to search for.
* @param pattern_len The length of the pattern.
* @param max_edit_distance The maximum allowed edit distance for a match.
* @return A structure containing all matches found.
*/
myers_matches_t myers_search_approx(const char *text, size_t text_len,
                                    const char *pattern, size_t pattern_len,
                                    uint64_t max_edit_distance);



/** 
* Find the first exact occurrence of pattern in text. 
* @param text The text to search within.
* @param text_len The length of the text.
* @param pattern The pattern to search for.
* @param pattern_len The length of the pattern.
* @return The position of the first match, or -1 if no match is found.
*/
size_t myers_find_first(const char *text, size_t text_len,
                          const char *pattern, size_t pattern_len);

           
/** 
* Free memory allocated by myers-search functions.
*
* @param matches Myers matches structure to free.
*/
void myers_free_matches(myers_matches_t *matches);


/**
* Get a human-readable error message for the last operation.
*
* @return Error message string.
*/
const char* myers_get_last_error_message(void);

/**
* Configuration constants.
*/
#define MYERS_MAX_PATTERN_LEN 64    // Maximum pattern length for basic algorithm
#define MYERS_WORD_SIZE 64          // Bit-vector word size

#endif /* MYERS_H */
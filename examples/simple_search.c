/**
 * simple_search.c - Basic string matching example
 */

#include "myers.h"
#include <stdio.h>
#include <string.h>

int main(void) {
    const char *text = "hey there buddy chum pal friend buddy pal chum bud friend fella brother amigo pal buddy friend chummy chum chum pal i don't mean to be rude my friend pal home slice bread slice dawg";
    const char *pattern = "bread slice";
    
    printf("Text: %s\n", text);
    printf("Pattern: %s\n\n", pattern);
    
    // Find first occurrence
    ssize_t pos = myers_find_first(text, strlen(text), pattern, strlen(pattern));
    
    if (pos >= 0) {
        printf("Found at position: %zd\n", pos);
    } else {
        printf("Pattern not found\n");
    }
    
    return 0;
}
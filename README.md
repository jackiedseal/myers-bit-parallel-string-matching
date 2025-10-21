# ⛷️ Myers's Bit-Parallel String Matching Algorithm
A C implementation of Myers' bit-parallel algorithm for fast string matching, supporting both exact and approximate (fuzzy) matching.

## About

This library implements the algorithm described in Gene Myers' 1999 paper ["A fast bit-vector algorithm for approximate string matching based on dynamic programming"](https://doi.org/10.1145/316542.316550). 


## The Approximate String Matching Problem
**Inputs** 
- A query `pattern` of length $m$
- A body of `text` of length $n$
- A maximum "edit distance" `k` (optional)

**Output**
- All locations in `text` at which the `pattern` matches a substring of `text` with `k`-or-fewer differences.

## Algorithm Details
- The classical dynamic programming approach computes a $(m+1)\times(n+1)$ edit distance matrix and runs in $O(mn)$ time.
- A trick from Ukkonen reduces runtime to $O(kn)$.
- Myers's algorithm presents an elegant improvement to these approaches by instead using bit-vectors to encode the edit distance matrix and then exploiting the hardware parallelism of bit-vector operations. The result is a $O(kn/w)$ runtime, where $w$ is the size of a machine word.

## Quick Start

### Build
```bash
make
```

### Run Examples
```bash
# Simple exact matching
./build/bin/simple_search
```

## API Reference

### Exact Matching
```c
// Find all exact matches
myers_result_t myers_search(const char *text, size_t text_len,
                           const char *pattern, size_t pattern_len);

// Find first match only
ssize_t myers_find_first(const char *text, size_t text_len,
                        const char *pattern, size_t pattern_len);
```

### Approximate Matching
```c
// Find matches within a certain max edit distance (k)
myers_result_t myers_search_approx(const char *text, size_t text_len,
                                  const char *pattern, size_t pattern_len,
                                  int max_dist);
```

### Parsing Match Results
```c
myers_result_t result = myers_search(text, text_len, pattern, pattern_len);

// Iterate through matches
for (size_t i = 0; i < result.count; i++) {
    printf("Position: %zu, Distance: %d\n",
           result.matches[i].position,
           result.matches[i].edit_distance);
}

// Free results when done
myers_free_result(&result);
```

## Building and Testing
### Available Make Targets
```bash
make              # Build library and examples
make test         # Build and run unit tests
make examples     # Build example programs
make clean        # Remove build artifacts
make help         # Show all available targets
```

### Running Tests
```bash
make test
```

Tests cover:
- Exact matching (single, multiple, overlapping matches)
- Edge cases (empty strings, NULL pointers)
- Case sensitivity
- Approximate matching
- Stress testing with long patterns etc

### Limitations

Currently, we assume that the maximum pattern length is no more than the length of a machine word (64 bits).

## Use Cases

Mostly interested in the **bioinformatics** applications of this algorithm (ie. for DNA/protein sequence matching), but, of course, it's also useful for garden-variety fast *text search* in documents, fuzzy search for **spell check** (ie approximate matches for typoes 🙃), etcetera.

## References

- Myers, G. (1999). "A fast bit-vector algorithm for approximate string matching based on dynamic programming." *Journal of the ACM*, 46(3), 395-415.
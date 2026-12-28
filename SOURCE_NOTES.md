# Implementation notes

- The workload is fixed at 12,000 integers divided into 12 groups.
- Use positive values small enough to keep integer sums within range. Input
  conversion and thread-creation errors are not fully validated.
- Thread IDs pass through `intptr_t` for 64-bit portability, and thread entry
  functions return `NULL` after completing their calculations.
- The sample generator creates repeatable input for checking the output.

# Pthread Numerical Analyzer

A 2022 C operating-systems project by Sadman Saquib demonstrating hierarchical
thread creation and aggregation with POSIX threads.

The program divides 12,000 integers into 12 slices of 1,000. Each slice worker
creates three computation threads for the sum, the square root of the sum of
squares (Euclidean norm), and the geometric mean. The main thread joins the
workers and reports each slice's results and the maximum of each metric.

## Build and run

Requires a C compiler with pthread support and Python 3 for the optional sample
generator. Linux is the intended platform; MinGW with winpthreads also works.

```sh
make
python3 examples/generate_input.py
./build/numerical-analyzer examples/numbers.txt build/results.txt
cat build/results.txt
```

For the generated positive input, the maximum sum is 12000, maximum Euclidean
norm is approximately 379.473319, and maximum geometric mean is approximately 12.

## Export restorations and limitations

The algorithm and fixed workload are preserved. Thread arguments now cast
through `intptr_t` for 64-bit portability, and the four thread entry functions
return `NULL`. Student-number comments and the source filename were removed.

Supply at least 12,000 positive integers with moderate values. The coursework
implementation does not validate every input conversion or thread operation;
fewer values, negative values, and integer overflow are not fully handled.
It demonstrates threading mechanics and does not claim a measured speedup.

See [source notes](SOURCE_NOTES.md) for provenance.

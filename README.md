# Pthread Numerical Analyzer

A C program that uses POSIX threads to calculate statistics across 12,000
integers. It splits the input into 12 groups of 1,000 and combines the results
after the worker threads finish.

Built for CS340 in 2022.

## Thread structure

Each group has a worker thread that starts three calculation threads:

- **Sum** of the integers in the group.
- **Euclidean norm:** the square root of the sum of squares.
- **Geometric mean** of the group.

The main thread waits for the workers with `pthread_join`, then writes each
group's results and the maximum value for each calculation to an output file.

## Build and run

Requires a C compiler with pthread support. Python 3 generates the sample input.
The program can run on Linux or Windows with MinGW and winpthreads.

```sh
make
python3 examples/generate_input.py
./build/numerical-analyzer examples/numbers.txt build/results.txt
cat build/results.txt
```

The sample has 12 groups containing repeated values from 1 through 12. The
expected maximum sum is **12000**, maximum norm is **379.473319**, and maximum
geometric mean is **12**.

Supply at least 12,000 positive integers. See [implementation notes](SOURCE_NOTES.md)
for details about input assumptions and thread portability.

## Sample output

With the generated input, the final summary is:

```text
Main program thread: Max of the Sums = 12000
Main program thread: Max of the root of the sum of the squares = 379.473319
Main program thread: Max of the Geometric Averages = 12.000000
```

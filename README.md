# DNA Patient Database (C)

A command-line program in C that stores patient records with a DNA sequence and runs basic sequence analysis on them.

## Features

1. Add a patient (ID, name, age, DNA sequence)
2. View all patients
3. Search by ID or by name
4. Analyze a DNA sequence: base counts and GC content
5. Compare two patients' DNA
6. Search all patients for a DNA pattern (motif)
7. Rank patients by GC content
8. Save to and load from `patients.txt`, so records persist between runs

## Build and run

```bash
gcc main.c -o dna_db
./dna_db
```

## What I practised

Structs and arrays, string handling, file I/O, input validation and simple sequence algorithms, all in standard C with no libraries.

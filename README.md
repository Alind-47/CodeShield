# CodeShield

CodeShield is a C++ tool for detecting structural similarity between source code.

Instead of comparing programs as plain text, CodeShield tokenizes C++ code, normalizes identifiers and literals, generates fingerprints using Rabin–Karp rolling hashes, applies the Winnowing algorithm, and compares the resulting fingerprints using Jaccard and Containment similarity metrics.

The project was built to understand the algorithms used in plagiarism detection systems while practicing C++, object-oriented design, and algorithm implementation.

## Motivation

While participating in Codeforces contests, I often noticed submissions that looked surprisingly similar even though variable names, formatting, or small parts of the code had been changed.

That made me curious about how plagiarism detection systems identify structurally similar programs instead of simply comparing text.

Since I enjoy C++ and Data Structures & Algorithms, I decided to build a simplified source code similarity detector from scratch. The goal of this project was to understand the core algorithms behind these systems and implement them in a clean, modular architecture.

## Features

- Lexical tokenization for C++ source files
- Identifier and literal normalization
- Rabin–Karp rolling hash fingerprint generation
- Winnowing fingerprint selection
- Jaccard similarity computation
- Containment similarity computation
- Modular object-oriented architecture
- Command line interface


## Algorithms Used

### Tokenization

Converts C++ source code into lexical tokens while ignoring comments and preprocessor directives.

### Normalization

Replaces user-defined identifiers and literals with canonical placeholders so that superficial edits do not affect similarity.

### Rabin–Karp Fingerprinting

Generates rolling hashes over consecutive token sequences.

### Winnowing

Selects representative fingerprints while significantly reducing the number of stored hashes.

### Similarity Computation

Computes both Jaccard Similarity and Containment between the fingerprint sets.

## Example Output

![Output](images/output.png)

## Current Limitations

- Supports C++ source files only.
- Performs lexical analysis instead of AST-based comparison.
- Does not expand macros.
- Compares two files at a time.

## Future Improvements

- Scope-aware identifier normalization
- AST-based similarity analysis
- Match visualization
- Multi-file comparison
- HTML reports

## Author

Alind Tyagi

BITS Pilani

Built as a personal project to explore the algorithms behind source code similarity detection while improving my C++ and software design skills.
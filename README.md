# C Data Structures & Game of Life

This repository contains two small C projects intended to demonstrate clean, modular C code:

1) **Integer Table (ordered set)** — a minimal integer "table" implemented as an ordered linked list with:
- insert (ignores duplicates)
- remove
- search
- iterator-style traversal (`firstItem` / `nextItem`)

2) **Conway's Game of Life** — a standalone implementation that simulates cellular automata generations.

## Project Layout

- `include/` — public headers
- `src/` — implementations
- `examples/` — small demo programs

## Build

Requires `gcc` (or clang) and `make`.

```bash
make
```

Build individual targets:

```bash
make table_demo
make life
```

## Run

```bash
./bin/table_demo
./bin/life
```

## Notes

- Compiled artifacts (`.o`, `.exe`, etc.) are intentionally excluded from the repo.
- The code is organized for readability and reuse.

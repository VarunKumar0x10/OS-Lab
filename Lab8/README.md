# Operating Systems Lab — Assignment 8
# Varun Kumar

## Memory Management in xv6 (x86)

This project extends xv6 with memory-management system calls and lazy heap allocation. The `source/` directory contains the assignment changes and user-space tests; use it with a compatible xv6 x86 base tree.

## Features

- **Virtual-to-physical translation:** `va2pa(int)` reports a user virtual address's physical address, or `-1` if it is unmapped or inaccessible.
- **Memory statistics:** `getmeminfo(struct meminfo *)` reports physical-page and process memory usage.
- **Page-table inspection:** `vmprint()` prints the calling process's page-table mappings and flags.
- **Lazy heap allocation:** `sbrk()` defers allocating pages until they are accessed; page faults allocate pages on demand.

User tests: `vatest`, `memtest`, `vmprinttest`, and `lazytest`.

## Build and run

You need a compatible xv6 x86 source tree, an i386 GCC/binutils toolchain, and QEMU. Apply the files under `source/` to the matching paths in the base tree, preserving its other files. Then, from the xv6 tree root, run:

```sh
make clean
make
make qemu-nox
```

At the xv6 shell, run the tests:

```text
vatest
memtest
vmprinttest
lazytest
```

Toolchain names and emulator options may vary by environment. The `source/` directory is not a complete standalone xv6 distribution.

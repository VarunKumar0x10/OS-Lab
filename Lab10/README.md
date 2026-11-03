# Operating Systems Assignment 10
## Varun Kumar


## Build and run

```sh
git clone https://github.com/mit-pdos/xv6-public.git xv6-public
git -C xv6-public checkout eeb7b415dbcb12cc362d0783e41c3d1f44066b17
cp xv6/* xv6-public/
cd xv6-public
make TOOLPREFIX=i686-elf- QEMU=qemu-system-i386 qemu-nox
```

In the xv6 shell, run `memtest`, `vttest`, `pagetest`, and `pagereplace`. If your cross compiler uses another prefix, change `TOOLPREFIX` accordingly. `pagetest` intentionally causes a page fault in its child process; the parent then returns to the shell.

The implementation was built and run with `i686-elf-gcc` and `qemu-system-i386`. The Makefile suppresses three warnings from unchanged upstream source that recent GCC versions treat as errors.

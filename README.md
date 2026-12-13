# adalloc

My own version of malloc in C, made it because I wanted to actually understand how memory management works under the hood.

It has `adalloc`, `adfree`, `acalloc` and `radelloc` (my versions of malloc, free, calloc and realloc). It grows the heap with `sbrk` and keeps every block in a linked list, each one with a small header that stores its size and whether it's free. When you free something it doesn't go back to the OS, it just gets marked free and reused by the next allocation that fits.

Stuff I had to figure out along the way:
- every pointer is 16-byte aligned, so the header is padded to 32 bytes and sizes get rounded up to a multiple of 16
- huge sizes return NULL instead of overflowing
- calloc zeroes the memory even when it reuses an old block
- realloc keeps the same block if it's already big enough, otherwise it moves your data to a new one

Build and run (on linux / wsl):

```
gcc -g -Wall main.c adalloc.c -o my_malloc
./my_malloc
```

`main.c` is just a test, it's way more fun to step through it in gdb and watch the blocks get reused.

It's a learning project, so it doesn't split big blocks, doesn't merge free neighbours, never gives memory back to the OS and isn't thread safe.

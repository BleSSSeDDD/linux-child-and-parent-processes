# Parent and child processes (coursework, 2024)

The parent calls `fork` and runs `child` with `execv`. Both print their process IDs.
The parent polls `waitpid` and prints the child's exit status.

Build and run from the same directory on Linux:

```sh
g++ child.cpp -o child
g++ parent.cpp -o parent
./parent one two
```

The child exits with status 1 on purpose.

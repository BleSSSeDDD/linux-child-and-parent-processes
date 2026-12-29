# Parent and child processes (coursework, 2024)

The parent calls `fork` and runs `child` with `execv`. Both print their process IDs.
The parent polls `waitpid` and prints the child's exit status.

On Linux, build both executables in the same directory. Run `parent` from anywhere.

```sh
g++ child.cpp -o child
g++ -std=c++17 parent.cpp -o parent
./parent one two
```

The child exits with status 1 on purpose.

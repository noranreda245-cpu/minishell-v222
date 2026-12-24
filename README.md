# Mini Shell

A small Unix-like command-line interpreter written in C. **Flex** tokenizes the input, **Bison** parses it, and the commands run through POSIX system calls (`fork`, `execvp`, `waitpid`, `pipe`, `dup2`, `open`, `close`).

## Features

| Feature | Example |
|---|---|
| External commands (searched in `PATH`) | `ls -l src` |
| Built-ins | `cd <dir>`, `pwd`, `exit` |
| Input / output redirection | `cat < in.txt`, `echo hi > out.txt`, `echo hi >> out.txt` |
| Single pipe | `ls src \| grep .c` |
| Background execution | `sleep 1 &` |
| Variables | `NAME=value`, `echo $NAME` |
| Comments | `ls # list files` |

## Getting Started

Requirements: `gcc`, `make`, `flex`, `bison`.

```bash
# Debian / Ubuntu
sudo apt-get install build-essential flex bison

git clone https://github.com/kady-x/minishell.git
cd minishell
make
./minishell
```

Leave the shell with `exit` or `Ctrl+D`. Run `make clean` to remove build output.

## Screenshots

These images are rendered from the output of real runs of the shell.

### Build
![Building with make](screenshots/build.png)

### Built-in commands
![cd and pwd, including error cases](screenshots/builtins.png)

### Environment variables
![Setting and expanding variables](screenshots/env_variables.png)

### I/O redirection
![Output, append and input redirection](screenshots/io_redirection.png)

### Pipes and background jobs
![A pipe and a background command](screenshots/pipes_and_background.png)

### Errors and exit
![Unknown command, syntax errors and exit](screenshots/errors_and_exit.png)

## Limitations

- Only one pipe per command line.
- No quoting or escaping: quotes are passed through as ordinary characters.
- No `;`, `&&`, `||`, `2>`, wildcards, `${VAR}` or `$?`.
- `#` starts a comment even in the middle of a word.
- Redirection is not applied to built-ins (for example, `pwd > file` prints to the terminal).
- **Known bug:** input such as `ls --color=auto`, `echo a=b`, `ls | wc | wc` or `echo x & y` runs only the first part and then **exits the shell**.

## Project Structure

```text
.
├── src/
│   ├── command.h / command.c     # Command and pipeline data structures
│   ├── builtins.h / builtins.c   # Built-in commands (cd, pwd, exit)
│   ├── executor.h / executor.c   # Process execution, redirection and pipes
│   └── main.c                    # Main REPL loop and prompt handling
├── parser/
│   ├── shell.l                   # Flex scanner specification
│   └── shell.y                   # Bison grammar
├── screenshots/                  # Images used in this README
├── Makefile
├── LICENSE
└── README.md
```

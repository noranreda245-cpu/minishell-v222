# 🐚 Mini Shell

> A tiny Unix shell, built from scratch in C with Flex and Bison.

## ⚡ Quick Start

```bash
sudo apt-get install build-essential flex bison   # Debian / Ubuntu
make
./minishell
```

## 💻 Try It

```text
minishell> echo first_line > out.txt
minishell> echo second_line >> out.txt
minishell> cat < out.txt
first_line
second_line
minishell> cat out.txt | wc -l
2
minishell> COURSE=CSE233_OS
minishell> echo $COURSE
CSE233_OS
minishell> exit
```

## ✨ What It Can Do

- **Run programs** found in your `PATH`
- **Built-ins:** `cd`, `pwd`, `exit`
- **Redirect** input and output: `<`, `>`, `>>`
- **Pipe** two commands together: `ls src | grep .c`
- **Run in the background:** `sleep 1 &`
- **Variables:** `NAME=value`, then `$NAME`
- **Comments:** anything after `#`

## ⚙️ How It Works

```text
your input  →  Flex (tokens)  →  Bison (grammar)  →  Executor (fork / exec / pipe)
```

| File | Role |
|---|---|
| `parser/shell.l` | Splits the line into tokens and expands variables |
| `parser/shell.y` | Turns tokens into commands |
| `src/executor.c` | Runs processes, redirections and pipes |
| `src/builtins.c` | `cd`, `pwd`, `exit` |
| `src/command.c` | Command and pipeline data structures |
| `src/main.c` | The main prompt loop |

## 🚧 Known Limitations

- One pipe per line only.
- No quotes, `;`, `&&`, `||`, `2>`, wildcards, `${VAR}` or `$?`.
- `#` starts a comment even in the middle of a word.
- Redirection does not apply to built-ins.
- **Bug:** lines such as `ls --color=auto`, `echo a=b`, `ls | wc | wc` or `echo x & y` run only the first part, then the shell exits.

---

# Unix MiniShell

A lightweight Unix command-line interpreter implemented in C. This project provides a basic shell environment supporting external command execution, I/O redirection and command pipelines.

## Features

- **Command execution:** Runs external programs using `fork()` and `execvp()`.
- **Input redirection (`<`):** Redirects standard input from a file.
- **Output redirection (`>`):** Redirects standard output to a file, overwriting its contents.
- **Output appending (`>>`):** Redirects standard output to a file, appending new output without overwriting existing content.
- **Pipelines (`|`):** Connects two commands, forwarding the standard output of the first command to the standard input of the second.
- **Process management:** Creates and manages child processes using `fork()` and `waitpid()`.

## Requirements

- Linux or another Unix-like operating system.
- GCC compiler.
- GNU Make.

## Project Structure

```text
.
├── minishell.c      # Main shell implementation
├── fragmenta.c     # Command parsing implementation
├── fragmenta.h     # Command parsing header
├── Makefile        # Build and execution rules
└── README.md
```

## Installation & Compilation

Clone the repository:

```bash
git clone https://github.com/Perkins0001/Minishell/
cd Minishell
```

Compile the project:

```bash
make minishell
```

This generates the `minishell` executable in the project directory.

Alternatively, you can compile it manually:

```bash
gcc -c fragmenta.c -g -Wall
gcc fragmenta.o minishell.c -g -o minishell -Wall
```

## Running the Shell

Start the shell by executing:

```bash
./minishell
```

You should see the following prompt:

```text
minishell\>
```

Enter commands just as you would in a regular Unix shell.

To exit the shell:

```bash
exit
```

## Usage Examples

### Basic command execution

```bash
minishell\> ls -l
minishell\> pwd
minishell\> whoami
```

### Input redirection

Read input from a file:

```bash
minishell\> wc -l < input.txt
```

### Output redirection

Write command output to a file (overwriting existing contents):

```bash
minishell\> ls -l > output.txt
```

### Output appending

Append command output to an existing file:

```bash
minishell\> echo "New entry" >> output.txt
```

### Command pipelines

Connect two commands using a pipe:

```bash
minishell\> ls -l | grep ".c"
```

The output of the first command is passed directly as input to the second command.

## Implementation Details

The shell relies on several fundamental Unix system calls:

| Function | Purpose |
|---|---|
| `fork()` | Creates child processes. |
| `execvp()` | Executes external programs. |
| `waitpid()` | Waits for child processes to finish. |
| `pipe()` | Creates communication channels between processes. |
| `dup2()` | Redirects standard input and output. |
| `open()` | Opens files for input/output redirection. |
| `close()` | Closes file descriptors. |

Command execution and redirection are handled in separate functions, while command parsing is delegated to the `fragmenta` module.

## Current Limitations

This is an educational implementation of a basic Unix shell. It does not aim to provide all the features of a fully-fledged shell such as Bash.

Current limitations include:

- Pipelines are limited to two commands.
- No support for background execution (`&`).
- No built-in commands apart from `exit`.
- No environment variable expansion.
- No wildcard expansion or command substitution.
- No advanced quoting or escaping support.

## Cleaning Build Files

Remove the generated executable and object files:

```bash
make clean
```

---

**Developed in C as an exercise in Unix process management, system calls, file descriptors and inter-process communication for the Operating Systems subject**

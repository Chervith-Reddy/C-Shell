# C-Shell

A custom Unix shell built from scratch in C, implementing core shell functionalities including command execution, I/O redirection, piping, signal handling, and process management.

## Features

| Feature | Description |
|---------|-------------|
| **Command Execution** | Foreground and background process execution with `&` and `;` separators |
| **I/O Redirection** | Input (`<`), output (`>`), and append (`>>`) redirection |
| **Piping** | Multi-stage command piping with `\|` |
| **Built-in Commands** | `hop` (cd), `reveal` (ls), `seek` (find), `proclore` (process info), `log` (history) |
| **Signal Handling** | Custom handlers for `Ctrl+C` (SIGINT), `Ctrl+Z` (SIGTSTP), and `Ctrl+D` (exit) |
| **Background Processes** | Track, manage, and list background processes with `activities` |
| **Process Control** | `fg`/`bg` to move processes between foreground and background |
| **Ping** | Send signals to processes by PID |
| **Neonate** | Display most recent PID at intervals |
| **iMan** | Fetch man pages from the internet |
| **Command History** | Persistent log stored in `log.txt` with deduplication |

## Project Structure

```
├── main.c              # Entry point, command parsing, and main loop
├── foreground.c/h      # Foreground and background process execution
├── IO_redirection.c/h  # Input/output redirection handling
├── pipes.c/h           # Pipe implementation
├── hop.c/h             # Directory navigation (cd equivalent)
├── reveal.c/h          # File listing (ls equivalent)
├── seek.c/h            # File/directory search (find equivalent)
├── proclore.c/h        # Process information display
├── log.c/h             # Command history management
├── activities.c/h      # Background process tracking
├── fgbg.c/h            # fg/bg process control
├── ping.c/h            # Signal sending to processes
├── neonate.c/h         # Recent PID display
├── iMan.c/h            # Online man page fetcher
├── display.c/h         # Shell prompt rendering
├── input.c/h           # Input parsing and tokenization
├── lib.h               # Common header includes
└── makefile            # Build configuration
```

## Build & Run

```bash
make main
./a.out
```

## Tech Stack
- **Language:** C
- **System Calls:** fork, exec, waitpid, pipe, dup2, signal, kill
- **Platform:** Linux

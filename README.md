*This project has been created as part of the 42 curriculum by cdusmane.*

# Minitalk

## Description

Minitalk is a small C client-server program that exchanges a string using UNIX signals. The server prints its process ID when it starts. The client encodes each character as eight bits and sends each bit to the server using `SIGUSR1` for `0` and `SIGUSR2` for `1`.

The project explores inter-process communication, signal handling, and bitwise operations. The current implementation is the mandatory client/server version; it does not implement the bonus acknowledgement or Unicode features. Standard UNIX signals are not queued, so the client's fixed delay is not a guarantee of reliable delivery under all system loads.

## Instructions

### Requirements

- A C compiler (`gcc` is used by the root Makefile).
- GNU Make.
- A POSIX-compatible system with `SIGUSR1` and `SIGUSR2`.

### Build

From the repository root, build both executables:

```sh
make
```

This creates `server` and `client`. To remove the generated executables, run:

```sh
make clean
```

### Run

Start the server in one terminal. It prints the PID that the client needs:

```sh
./server
```

In another terminal, pass that PID and the message as the client's two arguments:

```sh
./client <server_pid> "Hello from Minitalk"
```

The server remains running for subsequent client invocations. Stop it with `Ctrl+C`.

## Resources

- [`signal(7)`](https://man7.org/linux/man-pages/man7/signal.7.html) and [`kill(2)`](https://man7.org/linux/man-pages/man2/kill.2.html) for UNIX signal behavior and process signaling.
- [`sigaction(2)`](https://man7.org/linux/man-pages/man2/sigaction.2.html) for installing signal handlers.

For this documentation update, AI was used to read the project subject, summarize the existing client/server behavior, and draft this README. The C program logic was not generated or changed as part of this update.
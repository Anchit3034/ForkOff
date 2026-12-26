# ForkOff

**ForkOff** is a lightweight, custom UNIX shell written in C. It focuses on process isolation, efficient memory usage, and memory leaks(Yes they are there(I am working on it, to acheive zero memory leaks)).

It was built from scratch as a hands-on systems programming project, drawing on *Beej's Guide to C Programming*, Linux `man` pages, and direct observation of POSIX shell behavior.

---

## 🚀 Features

- **Process Management:** Runs system binaries using `fork()`, `execvp()`, and `waitpid()`.
- **Built-in Commands:** Core commands such as `cd` and `exit` run in the parent process.
- **Dynamic Memory Handling:** Custom string parsing and tokenization built on raw C allocations (`malloc`, `realloc`, `free`).
- **Memory Safety:** Heap management verified with Valgrind to produce no leaks.

---

## 🛠️ Build & Run

### Prerequisites

- `gcc` compiler
- `make` build tool
- Linux or a POSIX-compliant environment

### Compile

```bash
make
```

### Run

```bash
./ForkOff
```

---

## 🗺️ Roadmap

- [x] Single-file REPL engine and POSIX process execution loop
- [x] Modularized codebase (`parser.c`, `builtins.c`, `exec.c`)
- [X]  I/O redirection (`>`, `<`) via `dup2()`
- [ ] **In Progress** Multi-stage command pipelines (`|`) via `pipe()`
- [ ] **Next:** Robust signal handling (`SIGINT`, `SIGTSTP`)

---

## 🤝 Seeking Feedback & Code Reviews

I'm actively looking for code reviews and community feedback on:

- Memory safety and pointer boundary edge cases
- Idiomatic C design and readability
- Architectural patterns for IPC and piping

If you find this project interesting or educational, consider leaving a ⭐ on the repository!

---

## ❤️ Sponsor

If ForkOff helped you learn or saved you time, you can support its development through [GitHub Sponsors](https://github.com/sponsors/Anchit3034).

[![Sponsor](https://img.shields.io/badge/Sponsor-%E2%9D%A4-pink?logo=github)](https://github.com/sponsors/Anchit3034)

---

## 📜 License & Attribution

This project is open source. You are free to use, modify, and distribute it, provided you include attribution by linking back to this repository and crediting **Anchit Jain**.

---

> *"Do. Or do not. There is no try."*

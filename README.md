# CW - Custom WC

A custom implementation of the Unix `wc` (word count) command written in C.

This project was completed as part of the **"Build Your Own wc Tool" coding challenge** from Coding Challenges. The goal of the challenge is to recreate a real-world Unix command-line utility while practicing file handling, command-line argument parsing, and text processing.

---

## Features

✅ Count lines
✅ Count words
✅ Count bytes
✅ Count characters
✅ Read input from files
✅ Read input from standard input (`stdin`)
✅ Support UTF-8 and multibyte characters
✅ Command-line interface similar to Unix `wc`

---

## Supported Options

| Option | Description |
|--------|-------------|
| `-c` | Count bytes |
| `-l` | Count lines |
| `-w` | Count words |
| `-m` | Count characters |
| No option | Display lines, words, and bytes |

---

## Build and Run

Compile the project using:

```bash
make
```

Run:

```bash
./wc test.txt
```

---

## Reference

Coding Challenges - Build Your Own `wc` Tool:
https://codingchallenges.fyi/challenges/challenge-wc

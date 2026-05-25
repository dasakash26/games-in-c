# Games in C

A small collection of small games written in C.

## Games

- `Dodgefall` — dodge falling objects, survive, and increase your score. Source: `Dogefall/Dodgefall.c`.

## Tech

- C
- raylib

## Build & Run

Install `raylib` first and ensure `pkg-config` is available.

### macOS (Homebrew)

````sh
brew install raylib pkg-config
cc -o Dogefall/Dodgefall Dogefall/Dodgefall.c $(pkg-config --cflags --libs raylib)
./Dogefall/Dodgefall

### Linux (Debian/Ubuntu)

```sh
sudo apt update
sudo apt install libraylib-dev pkg-config build-essential
cc -o Dogefall/Dodgefall Dogefall/Dodgefall.c $(pkg-config --cflags --libs raylib)
./Dogefall/Dodgefall
````

### Notes

- Use `pkg-config` to provide the correct compiler and linker flags for `raylib`.
- If your system packages for `raylib` are not available, see the official raylib build instructions.

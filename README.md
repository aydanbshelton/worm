# Worm

**Worm** is a very simple version of the well-known game Snake written in C++ with raylib.

Although it is far from the best implementation of the game, this project was pretty nice for learning C++ and simple game logic.

## Building from Source

A compiled binary will not be provided; as such, it must be compiled from source. This can be done on a Linux / MacOS system with:

```bash
git clone https://github.com/aydanbshelton/worm.git
cd worm
cmake -S . -B build && cmake --build build --target snake
```

Then, to run:

```bash
./build/snake
```

I am unsure of the process for Windows - it could be largely the same.
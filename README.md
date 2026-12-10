<<<<<<< HEAD
# vector-lab

A small C++17 project built around the idea of a dynamic array.

- `include/dynarray.hpp`: a growable array template, similar to std::vector
  (push_back, insert, erase, at, iterators, copy and move).
- `include/vec3.hpp`: 3D vector math (add, scale, dot, cross, length, normalize).
- `src/main.cpp`: a particle simulation in the terminal. Particles fall, bounce
  off the floor, get pulled toward a point and die after a while. The particles
  live in a DynArray.
- `tests/test_dynarray.cpp`: tests for the container and the vector math.

## Build and run

    make
    make test
    ./vectorlab 300 7

The first argument is the number of frames, the second is the random seed.

Without make (for example on Windows with MinGW):

    g++ -std=c++17 -O2 -Iinclude -o vectorlab src/main.cpp

The animation uses ANSI escape codes, so run it in Windows Terminal or any
Linux/macOS terminal.

## Notes

DynArray allocates with `new T[]`, so the element type needs a default
constructor.
=======
# C-projects
>>>>>>> a91450981b708d74aa881ae53379228f4e931e37

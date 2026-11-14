# SpaceIvaders
Space invaders emulator with C++ and SFML

## Build the project
Edit `Makefile` and select between using SFML
```
SYSLIB := SFML
```
or using SDL:
```
SYSLIB := SDL
```
After that, just call `make`:
```
$ make install
```
## Run the project
```
$ emu8080
```
## Run the CPU unit tests
Configure and build the tests with CMake from the repository root:

```powershell
cmake -S . -B build\cmake
cmake --build build\cmake --target cpu_unit_tests --config Debug
ctest --test-dir build\cmake -C Debug --output-on-failure
```

On the first configure, CMake fetches GoogleTest into the build directory. A C++
compiler and Git are required. The CPU unit tests do not require SFML.

## Controls
- c         : Insert a coin
- Enter     : Start button
- Arrows    : Move left, right
- Space     : Shoot

## TODO;s
- Convert function LoadRom to proper C++.
- Add support for Joystick, revamp input handling

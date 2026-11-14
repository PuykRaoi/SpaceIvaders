# SpaceInvaders
Space invaders emulator with C++ and SFML

## Build and run the game
The SFML game target is optional and requires SFML 2 (graphics, window, system,
and audio) to be installed and discoverable by CMake. No SFML installation is
performed by this project.

```powershell
cmake -S . -B build\sfml-win32 -A Win32 -DBUILD_SPACE_INVADERS=ON
cmake --build build\sfml-win32 --target space_invaders --config Debug
$env:PATH = "C:\Libraries\SFML-2.6.2\bin;$env:PATH"
.\build\sfml-win32\Debug\space_invaders.exe
```

The downloaded SFML binaries are 32-bit, so configure a Win32 build in a new
build directory (CMake cannot change the architecture of an existing build
directory). CMake automatically checks `C:\Libraries\SFML-2.6.2`. To use SFML
from a different location, set `SFML_DIR` to the directory containing
`SFMLConfig.cmake`, for example:

```powershell
cmake -S . -B build\cmake -DBUILD_SPACE_INVADERS=ON -DSFML_DIR="D:\Libraries\SFML\lib\cmake\SFML"
```

Run the executable from the repository root so it can find the `invaders` ROM
and `sounds` directory. The game target is disabled by default; CPU tests and
the diagnostic can be built without SFML.

## Run the CPU unit tests
Configure and build the tests with CMake from the repository root:

```powershell
cmake -S . -B build\cmake
cmake --build build\cmake --target cpu_unit_tests --config Debug
ctest --test-dir build\cmake -C Debug --output-on-failure
```

On the first configure, CMake fetches GoogleTest into the build directory. A C++
compiler and Git are required. The CPU unit tests do not require SFML.

## Run the CPU diagnostic
Build and run the standalone diagnostic from the repository root:

```powershell
cmake --build build\cmake --target cpu_diagnostic --config Debug
.\build\cmake\Debug\cpu_diagnostic.exe
```

The diagnostic loads `cpu_test\cpudiag.bin` and emulates the CP/M console calls
needed by the ROM. It exits with a nonzero status if the CPU diagnostic reports
a failure.

## Controls
- c         : Insert a coin
- Enter     : Start button
- Arrows    : Move left, right
- Space     : Shoot

## TODO;s
- Convert function LoadRom to proper C++.
- Add support for Joystick, revamp input handling

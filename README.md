# Snake Game GUI - C++ Version

A modern, graphical version of the classic Snake game built with C++ and SFML.

## Features

- **Modern GUI**: Beautiful graphics with smooth animations
- **Responsive Controls**: WASD keys or Arrow keys for movement
- **Visual Elements**: 
  - Green snake body with yellow head
  - Red circular food
  - Grid background for better visibility
- **Score System**: Real-time score display
- **Game Over Screen**: Restart option with 'R' key
- **Progressive Difficulty**: Speed increases as you eat more food
- **Smooth Gameplay**: 60 FPS with proper timing

## Screenshots

The game features:
- 800x600 pixel window
- 20x20 grid gameplay area
- Clean, modern interface
- Smooth snake movement

## Installation

### Prerequisites

- C++ compiler (GCC, Clang, or MSVC)
- CMake 3.10 or higher
- SFML 2.5 or higher

### Installing SFML

#### Windows
1. **Using vcpkg (Recommended)**:
   ```bash
   vcpkg install sfml
   ```

2. **Using MSYS2**:
   ```bash
   pacman -S mingw-w64-x86_64-sfml
   ```

3. **Manual Installation**:
   - Download from [SFML website](https://www.sfml-dev.org/download.php)
   - Extract to a folder
   - Add to PATH or specify in CMake

#### Linux
```bash
# Ubuntu/Debian
sudo apt-get install libsfml-dev

# Fedora
sudo dnf install SFML-devel

# Arch
sudo pacman -S sfml
```

#### macOS
```bash
# Using Homebrew
brew install sfml

# Using MacPorts
sudo port install sfml
```

### Building the Game

#### Using CMake (Recommended)
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

#### Using the Build Script (Windows)
Simply double-click `build.bat` or run it from command prompt.

#### Manual Compilation
```bash
g++ -c SnakeGameGUI.cpp -I/path/to/sfml/include
g++ SnakeGameGUI.o -o SnakeGameGUI -L/path/to/sfml/lib -lsfml-graphics -lsfml-window -lsfml-system
```

## How to Play

### Controls
- **W** or **↑** - Move Up
- **S** or **↓** - Move Down
- **A** or **←** - Move Left
- **D** or **→** - Move Right
- **R** - Restart (after game over)

### Game Rules
1. Control the snake to eat the red food
2. Avoid hitting the walls or your own body
3. Each food eaten increases your score by 10 points
4. The snake grows longer with each food eaten
5. Game speed increases slightly as you progress
6. Game ends when you collide with walls or yourself

### Objective
Achieve the highest score possible by eating as much food as you can without dying!

## File Structure

```
├── SnakeGameGUI.cpp    # Main game source code
├── CMakeLists.txt      # CMake build configuration
├── build.bat          # Windows build script
├── README.md          # This file
└── SnakeGame.cpp      # Original console version
```

## Technical Details

- **Language**: C++17
- **Graphics Library**: SFML 2.5+
- **Architecture**: Object-oriented design with clean separation of concerns
- **Performance**: 60 FPS with smooth animations
- **Cross-platform**: Works on Windows, Linux, and macOS

## Troubleshooting

### Common Issues

1. **SFML not found**:
   - Ensure SFML is properly installed
   - Check if SFML is in your PATH
   - Verify SFML version compatibility

2. **Compilation errors**:
   - Make sure you have a C++17 compatible compiler
   - Check SFML library paths in CMake
   - Ensure all dependencies are installed

3. **Runtime errors**:
   - Copy SFML DLLs to the executable directory (Windows)
   - Check font file availability
   - Verify graphics driver compatibility

### Getting Help

If you encounter issues:
1. Check the error messages carefully
2. Verify SFML installation
3. Ensure all dependencies are met
4. Check compiler compatibility

## Contributing

Feel free to contribute improvements:
- Bug fixes
- New features
- Performance optimizations
- UI enhancements

## License

This project is based on the original Snake Game by TheKittyKat and Nazim Nazari, converted to GUI by AI Assistant.

## Credits

- **Original Console Version**: TheKittyKat, Nazim Nazari (December 2017)
- **GUI Conversion**: AI Assistant
- **Graphics Library**: SFML Development Team 
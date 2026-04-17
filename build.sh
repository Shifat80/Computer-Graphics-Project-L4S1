#!/bin/bash
# Build script for Space Shooter Game on Linux/macOS

echo "========================================"
echo "Building 2D Space Shooter Game"
echo "========================================"
echo ""

# Detect OS
OS=$(uname -s)

if [ "$OS" = "Darwin" ]; then
    # macOS
    echo "Detected macOS"
    echo "Compiling SpaceShooter.cpp..."
    g++ SpaceShooter.cpp -o SpaceShooter -framework OpenGL -framework GLUT
elif [ "$OS" = "Linux" ]; then
    # Linux
    echo "Detected Linux"
    
    # Check if FreeGLUT is installed
    if ! ldconfig -p | grep -q libglut; then
        echo "WARNING: FreeGLUT not found!"
        echo ""
        echo "Please install FreeGLUT:"
        echo "  Ubuntu/Debian: sudo apt-get install freeglut3 freeglut3-dev"
        echo "  Fedora: sudo dnf install freeglut freeglut-devel"
        echo "  Arch: sudo pacman -S freeglut"
        echo ""
        exit 1
    fi
    
    echo "Compiling SpaceShooter.cpp..."
    g++ SpaceShooter.cpp -o SpaceShooter -lglut -lGLU -lGL
else
    echo "Unknown operating system: $OS"
    exit 1
fi

# Check if compilation was successful
if [ $? -eq 0 ]; then
    echo ""
    echo "========================================"
    echo "Build successful!"
    echo "========================================"
    echo ""
    echo "Run ./SpaceShooter to play the game"
    echo ""
    
    # Make executable
    chmod +x SpaceShooter
    
    # Ask if user wants to run the game
    read -p "Do you want to run the game now? (y/n): " run
    if [ "$run" = "y" ] || [ "$run" = "Y" ]; then
        echo ""
        echo "Starting game..."
        ./SpaceShooter
    fi
else
    echo ""
    echo "========================================"
    echo "Build failed!"
    echo "========================================"
    echo ""
    echo "Please check:"
    echo "1. g++ compiler is installed"
    echo "2. OpenGL and FreeGLUT libraries are installed"
    echo "3. SpaceShooter.cpp exists in current directory"
    echo ""
    exit 1
fi

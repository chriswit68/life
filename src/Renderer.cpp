#include "Renderer.h"
#include <iostream>
#include <sstream>

#ifdef _WIN32
#include <windows.h>
#else
#include <cstdlib>
#endif

Renderer::Renderer(char aliveChar, char deadChar)
    : aliveChar_(aliveChar), deadChar_(deadChar) {
}

void Renderer::render(const Grid& grid, size_t generation) const {
    clearScreen();

    size_t width = grid.getWidth();
    size_t height = grid.getHeight();

    // Header mit Generationsnummer
    std::cout << "=== Game of Life - Generation " << generation << " ===\n";
    
    // Oberer Rahmen
    std::cout << createBorder(width) << '\n';

    // Grid-Inhalt
    for (size_t y = 0; y < height; ++y) {
        std::cout << '|';
        for (size_t x = 0; x < width; ++x) {
            char c = grid.isAlive(x, y) ? aliveChar_ : deadChar_;
            std::cout << c;
        }
        std::cout << "|\n";
    }

    // Unterer Rahmen
    std::cout << createBorder(width) << '\n';
    std::cout << std::flush;
}

void Renderer::clearScreen() const {
#ifdef _WIN32
    // Windows: Verwende Windows API
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD coordScreen = { 0, 0 };
    DWORD cCharsWritten;
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    DWORD dwConSize;

    if (!GetConsoleScreenBufferInfo(hConsole, &csbi)) {
        return;
    }

    dwConSize = csbi.dwSize.X * csbi.dwSize.Y;

    FillConsoleOutputCharacter(hConsole, (TCHAR)' ', dwConSize, coordScreen, &cCharsWritten);
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    FillConsoleOutputAttribute(hConsole, csbi.wAttributes, dwConSize, coordScreen, &cCharsWritten);
    SetConsoleCursorPosition(hConsole, coordScreen);
#else
    // Unix/Linux/Mac: Verwende ANSI Escape-Codes
    std::cout << "\033[2J\033[1;1H";
#endif
}

std::string Renderer::createBorder(size_t width) const {
    std::ostringstream oss;
    oss << '+';
    for (size_t i = 0; i < width; ++i) {
        oss << '-';
    }
    oss << '+';
    return oss.str();
}
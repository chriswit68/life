#include "Game.h"
#include "Renderer.h"
#include <iostream>
#include <string>
#include <chrono>
#include <thread>

/**
 * @brief Gibt die Hilfe-Nachricht aus
 */
void printUsage(const char* programName) {
    std::cout << "Game of Life - Conway's Zellulärer Automat\n\n";
    std::cout << "Verwendung: " << programName << " [Optionen]\n\n";
    std::cout << "Optionen:\n";
    std::cout << "  -w, --width <n>      Breite der Welt (Standard: 80)\n";
    std::cout << "  -h, --height <n>     Höhe der Welt (Standard: 40)\n";
    std::cout << "  -g, --generations <n> Anzahl der Generationen (Standard: 100)\n";
    std::cout << "  -d, --delay <ms>     Verzögerung zwischen Generationen in ms (Standard: 100)\n";
    std::cout << "  -p, --probability <f> Wahrscheinlichkeit für lebende Zellen (0.0-1.0, Standard: 0.3)\n";
    std::cout << "  --help               Diese Hilfe anzeigen\n\n";
    std::cout << "Beispiele:\n";
    std::cout << "  " << programName << " -w 100 -h 50 -g 200\n";
    std::cout << "  " << programName << " --width 60 --height 30 --generations 150 --delay 50\n";
}

/**
 * @brief Parst einen String als Integer
 */
bool parseInteger(const std::string& str, int& value) {
    try {
        value = std::stoi(str);
        return true;
    } catch (...) {
        return false;
    }
}

/**
 * @brief Parst einen String als Double
 */
bool parseDouble(const std::string& str, double& value) {
    try {
        value = std::stod(str);
        return true;
    } catch (...) {
        return false;
    }
}

int main(int argc, char* argv[]) {
    // Standard-Parameter
    int width = 80;
    int height = 40;
    int generations = 100;
    int delay = 100;  // Millisekunden
    double probability = 0.3;

    // Kommandozeilenargumente parsen
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--help") {
            printUsage(argv[0]);
            return 0;
        }
        else if ((arg == "-w" || arg == "--width") && i + 1 < argc) {
            if (!parseInteger(argv[++i], width) || width <= 0) {
                std::cerr << "Fehler: Ungültige Breite\n";
                return 1;
            }
        }
        else if ((arg == "-h" || arg == "--height") && i + 1 < argc) {
            if (!parseInteger(argv[++i], height) || height <= 0) {
                std::cerr << "Fehler: Ungültige Höhe\n";
                return 1;
            }
        }
        else if ((arg == "-g" || arg == "--generations") && i + 1 < argc) {
            if (!parseInteger(argv[++i], generations) || generations <= 0) {
                std::cerr << "Fehler: Ungültige Anzahl von Generationen\n";
                return 1;
            }
        }
        else if ((arg == "-d" || arg == "--delay") && i + 1 < argc) {
            if (!parseInteger(argv[++i], delay) || delay < 0) {
                std::cerr << "Fehler: Ungültige Verzögerung\n";
                return 1;
            }
        }
        else if ((arg == "-p" || arg == "--probability") && i + 1 < argc) {
            if (!parseDouble(argv[++i], probability) || probability < 0.0 || probability > 1.0) {
                std::cerr << "Fehler: Ungültige Wahrscheinlichkeit (muss zwischen 0.0 und 1.0 liegen)\n";
                return 1;
            }
        }
        else {
            std::cerr << "Fehler: Unbekanntes Argument '" << arg << "'\n";
            std::cerr << "Verwende --help für weitere Informationen\n";
            return 1;
        }
    }

    // Simulation starten
    std::cout << "Starte Game of Life Simulation...\n";
    std::cout << "Weltgröße: " << width << " x " << height << "\n";
    std::cout << "Generationen: " << generations << "\n";
    std::cout << "Verzögerung: " << delay << " ms\n\n";
    std::cout << "Drücke Ctrl+C zum Beenden...\n";
    std::this_thread::sleep_for(std::chrono::seconds(2));

    // Game und Renderer initialisieren
    Game game(static_cast<size_t>(width), static_cast<size_t>(height));
    Renderer renderer('#', '.');
    
    game.initialize(probability);

    // Haupt-Simulationsschleife
    for (int i = 0; i < generations; ++i) {
        renderer.render(game.getGrid(), game.getGeneration());
        
        // Verzögerung zwischen Frames
        std::this_thread::sleep_for(std::chrono::milliseconds(delay));
        
        game.step();
    }

    // Letzte Generation anzeigen
    renderer.render(game.getGrid(), game.getGeneration());

    std::cout << "\nSimulation beendet.\n";
    return 0;
}
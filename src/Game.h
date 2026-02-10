#ifndef GAME_H
#define GAME_H

#include "Grid.h"
#include <memory>

/**
 * @brief Implementiert die Game of Life Logik
 * 
 * Diese Klasse wendet die Regeln von Conway's Game of Life an:
 * - Geburt: Eine tote Zelle mit genau 3 lebenden Nachbarn wird lebendig
 * - Überleben: Eine lebende Zelle mit 2 oder 3 Nachbarn überlebt
 * - Tod: Alle anderen Zellen sterben
 */
class Game {
public:
    /**
     * @brief Konstruktor mit Weltgröße
     * @param width Breite der Welt
     * @param height Höhe der Welt
     */
    Game(size_t width, size_t height);

    /**
     * @brief Gibt das aktuelle Grid zurück
     */
    const Grid& getGrid() const { return *currentGrid_; }

    /**
     * @brief Initialisiert das Spiel mit zufälligem Zustand
     * @param probability Wahrscheinlichkeit für lebende Zellen
     */
    void initialize(double probability = 0.3);

    /**
     * @brief Führt einen Simulationsschritt durch
     * 
     * Wendet die Game of Life Regeln auf alle Zellen an:
     * - Geburt: 3 Nachbarn
     * - Überleben: 2-3 Nachbarn
     * - Tod: < 2 oder > 3 Nachbarn
     */
    void step();

    /**
     * @brief Gibt die aktuelle Generationsnummer zurück
     */
    size_t getGeneration() const { return generation_; }

    /**
     * @brief Setzt das Spiel zurück
     */
    void reset();

private:
    std::unique_ptr<Grid> currentGrid_;
    std::unique_ptr<Grid> nextGrid_;
    size_t generation_;
    size_t width_;
    size_t height_;

    /**
     * @brief Wendet die Game of Life Regeln auf eine einzelne Zelle an
     * @param x X-Koordinate
     * @param y Y-Koordinate
     * @return true wenn die Zelle im nächsten Schritt lebt
     */
    bool applyRules(size_t x, size_t y) const;
};

#endif // GAME_H
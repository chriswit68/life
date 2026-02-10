#ifndef GRID_H
#define GRID_H

#include <vector>
#include <cstddef>

/**
 * @brief Verwaltet den Zustand der Game of Life Welt
 * 
 * Die Grid-Klasse speichert den aktuellen Zustand jeder Zelle
 * und bietet Methoden zum Zugriff und zur Manipulation.
 */
class Grid {
public:
    /**
     * @brief Konstruktor für ein Grid mit gegebener Größe
     * @param width Breite des Grids
     * @param height Höhe des Grids
     */
    Grid(size_t width, size_t height);

    /**
     * @brief Gibt die Breite des Grids zurück
     */
    size_t getWidth() const { return width_; }

    /**
     * @brief Gibt die Höhe des Grids zurück
     */
    size_t getHeight() const { return height_; }

    /**
     * @brief Prüft, ob eine Zelle lebendig ist
     * @param x X-Koordinate
     * @param y Y-Koordinate
     * @return true wenn die Zelle lebt, false sonst
     */
    bool isAlive(size_t x, size_t y) const;

    /**
     * @brief Setzt den Zustand einer Zelle
     * @param x X-Koordinate
     * @param y Y-Koordinate
     * @param alive true für lebendig, false für tot
     */
    void setCell(size_t x, size_t y, bool alive);

    /**
     * @brief Initialisiert das Grid mit zufälligen lebenden Zellen
     * @param probability Wahrscheinlichkeit dass eine Zelle lebt (0.0 - 1.0)
     */
    void randomize(double probability = 0.3);

    /**
     * @brief Löscht alle Zellen (setzt alle auf tot)
     */
    void clear();

    /**
     * @brief Zählt die lebenden Nachbarn einer Zelle
     * @param x X-Koordinate
     * @param y Y-Koordinate
     * @return Anzahl der lebenden Nachbarn (0-8)
     */
    int countLiveNeighbors(size_t x, size_t y) const;

private:
    size_t width_;
    size_t height_;
    std::vector<std::vector<bool>> cells_;
};

#endif // GRID_H
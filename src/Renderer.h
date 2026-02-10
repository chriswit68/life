#ifndef RENDERER_H
#define RENDERER_H

#include "Grid.h"
#include <string>

/**
 * @brief ASCII-Renderer für die Game of Life Visualisierung
 * 
 * Zeigt das Grid als ASCII-Grafik in der Konsole an.
 */
class Renderer {
public:
    /**
     * @brief Konstruktor
     * @param aliveChar Zeichen für lebende Zellen (Standard: '█')
     * @param deadChar Zeichen für tote Zellen (Standard: ' ')
     */
    Renderer(char aliveChar = '#', char deadChar = '.');

    /**
     * @brief Rendert das Grid in die Konsole
     * @param grid Das zu rendernde Grid
     * @param generation Aktuelle Generationsnummer
     */
    void render(const Grid& grid, size_t generation) const;

    /**
     * @brief Löscht die Konsole (plattformabhängig)
     */
    void clearScreen() const;

    /**
     * @brief Setzt das Zeichen für lebende Zellen
     */
    void setAliveChar(char c) { aliveChar_ = c; }

    /**
     * @brief Setzt das Zeichen für tote Zellen
     */
    void setDeadChar(char c) { deadChar_ = c; }

private:
    char aliveChar_;
    char deadChar_;

    /**
     * @brief Erzeugt einen Rahmen um das Grid
     * @param width Breite des Rahmens
     * @return String mit der Rahmenlinie
     */
    std::string createBorder(size_t width) const;
};

#endif // RENDERER_H
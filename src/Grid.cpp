#include "Grid.h"
#include <random>
#include <ctime>

Grid::Grid(size_t width, size_t height)
    : width_(width), height_(height), cells_(height, std::vector<bool>(width, false)) {
}

bool Grid::isAlive(size_t x, size_t y) const {
    if (x >= width_ || y >= height_) {
        return false;
    }
    return cells_[y][x];
}

void Grid::setCell(size_t x, size_t y, bool alive) {
    if (x < width_ && y < height_) {
        cells_[y][x] = alive;
    }
}

void Grid::randomize(double probability) {
    static std::mt19937 rng(static_cast<unsigned>(std::time(nullptr)));
    std::uniform_real_distribution<double> dist(0.0, 1.0);

    for (size_t y = 0; y < height_; ++y) {
        for (size_t x = 0; x < width_; ++x) {
            cells_[y][x] = (dist(rng) < probability);
        }
    }
}

void Grid::clear() {
    for (auto& row : cells_) {
        std::fill(row.begin(), row.end(), false);
    }
}

int Grid::countLiveNeighbors(size_t x, size_t y) const {
    int count = 0;

    // Alle 8 Nachbarn prüfen
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            // Die Zelle selbst überspringen
            if (dx == 0 && dy == 0) {
                continue;
            }

            int nx = static_cast<int>(x) + dx;
            int ny = static_cast<int>(y) + dy;

            // Grenzen prüfen
            if (nx >= 0 && nx < static_cast<int>(width_) &&
                ny >= 0 && ny < static_cast<int>(height_)) {
                if (cells_[ny][nx]) {
                    ++count;
                }
            }
        }
    }

    return count;
}
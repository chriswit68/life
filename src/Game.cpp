#include "Game.h"

Game::Game(size_t width, size_t height)
    : currentGrid_(std::make_unique<Grid>(width, height)),
      nextGrid_(std::make_unique<Grid>(width, height)),
      generation_(0),
      width_(width),
      height_(height) {
}

void Game::initialize(double probability) {
    currentGrid_->randomize(probability);
    generation_ = 0;
}

void Game::step() {
    // Für jede Zelle die Regeln anwenden
    for (size_t y = 0; y < height_; ++y) {
        for (size_t x = 0; x < width_; ++x) {
            bool nextState = applyRules(x, y);
            nextGrid_->setCell(x, y, nextState);
        }
    }

    // Grids tauschen für den nächsten Schritt
    std::swap(currentGrid_, nextGrid_);
    ++generation_;
}

bool Game::applyRules(size_t x, size_t y) const {
    int neighbors = currentGrid_->countLiveNeighbors(x, y);
    bool isAlive = currentGrid_->isAlive(x, y);

    // Conway's Game of Life Regeln:
    // 1. Eine lebende Zelle mit 2 oder 3 Nachbarn überlebt
    // 2. Eine tote Zelle mit genau 3 Nachbarn wird geboren
    // 3. Alle anderen Zellen sterben oder bleiben tot

    if (isAlive) {
        // Überleben: 2 oder 3 Nachbarn
        return (neighbors == 2 || neighbors == 3);
    } else {
        // Geburt: genau 3 Nachbarn
        return (neighbors == 3);
    }
}

void Game::reset() {
    currentGrid_->clear();
    nextGrid_->clear();
    generation_ = 0;
}
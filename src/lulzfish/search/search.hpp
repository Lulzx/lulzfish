#pragma once

//==============================================================================
// Lulzfish Search (Minimal Alpha-Beta Baseline)
//==============================================================================

#include "lulzfish/core/movegen.hpp"
#include "lulzfish/core/position.hpp"

#include <cstdint>
#include <functional>

using lulzfish::core::Position;
using lulzfish::core::Color;

namespace lulzfish::search {

struct SearchLimits {
    int depth = 4;
    int threads = 1;
    // Time control. If movetime_ms > 0 the search runs iterative deepening up to
    // `depth` but aborts as soon as the budget is spent, returning the best move
    // from the last fully completed iteration. 0 means "no time limit, use depth".
    int movetime_ms = 0;
    // Node budget. If > 0 the search aborts once this many nodes are searched and
    // returns the best move from the last completed iteration. Gives flat, fast,
    // position-independent move cost (ideal for self-play data generation).
    std::uint64_t max_nodes = 0;

    // Contempt (in cp). Positive values make the engine avoid draws (return
    // slightly negative scores for repetition/stalemate), leading to more
    // decisive and aggressive play. Inspired by Patricia's default +30.
    int contempt = 30;
};

struct SearchResult {
    int score = 0;
    core::Move best_move = core::MOVE_NONE;
    core::Move pv[128] = {};
    int pv_length = 0;
    int depth = 0;
    std::uint64_t nodes = 0;
    int time_ms = 0;
};

[[nodiscard]] std::uint64_t nodes_searched();
void reset_nodes_searched();

using SearchInfoCallback = std::function<void(const SearchResult&)>;

int search(Position& pos, SearchLimits limits);
SearchResult search_root(Position& pos, SearchLimits limits, SearchInfoCallback on_info = nullptr);
void clear_search_state();

// For aggression logic in eval: snapshot of root material (cp, no king) by color.
int root_material(Color c);

// Basic self-play for data recording (foundation for future training of controller or graph net)
void self_play_game(int num_games = 1, int max_depth = 6, int max_moves = 80);

// Simple benchmarking: timed perft or self-play matches
void bench(int perft_depth = 4);

// Training stub for self-play data
void train_from_selfplay(const std::string& filename = "selfplay_data.txt");

} // namespace lulzfish::search

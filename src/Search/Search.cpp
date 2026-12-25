#include "Search.h"
#include "../Move-Generation/MoveGen.h"
#include "../Core/Attacks.h"
#include <algorithm>


int negamax(const int max_depth, const int depth, int alpha, const int beta) {
    nodes_explored++;
    if (depth >= MAX_DEPTH) return evaluate();
    if (max_depth <= 0) return quiescent_search(depth, alpha, beta);
    if (depth > 0) {
        if (half_move_clock >= 100) return 0;
        for (int i = 2; i <= std::min(hist_idx, half_move_clock); i += 2) {
            if (history[hist_idx - i].hash == hash) return 0;
        }
    }
    int legal_moves = 0;
    const COLOR user = to_move;
    int best_score = -INF;
    Move_List mv_list;
    generate_moves(mv_list);
    for (const auto m : mv_list) {
        make_move(m);
        if (!in_check(user)) {
            legal_moves++;
            const auto score = -negamax(max_depth - 1, depth + 1, -beta, -alpha);
            best_score = std::max(best_score, score);
            if (score > alpha) {
                alpha = score;
                if (!depth) best_move = m;
            }
        }
        undo_move(m);
        if (alpha >= beta) return best_score;
    }
    if (legal_moves) return best_score;
    return in_check(user) ? -CHECK_MATE + depth : 0;
}

int quiescent_search(const int depth, int alpha, const int beta) {
    nodes_explored++;
    if (depth >= MAX_DEPTH) return evaluate();
    const COLOR user = to_move;
    const int curr_val = evaluate();
    int best_score = curr_val;
    if (curr_val >= beta) return curr_val;
    alpha = std::max(alpha, curr_val);
    Move_List mv_list;
    generate_moves<true>(mv_list);
    for (const auto m : mv_list) {
        make_move(m);
        if (!in_check(user)) {
            auto score = -quiescent_search(depth + 1, -beta, -alpha);
            best_score = std::max(best_score, score);
            alpha = std::max(alpha, score);
        }
        undo_move(m);
        if (alpha >= beta) return best_score;
    }
    return best_score;
}
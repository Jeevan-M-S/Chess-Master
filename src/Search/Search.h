#ifndef CHESSMASTER_SEARCH_H
#define CHESSMASTER_SEARCH_H

#include "../Evaluation/Eval.h"
#include <chrono>

using get_time = std::chrono::steady_clock;

constexpr long long time_inf = 2e18;
inline MOVE best_move;
inline U64 nodes_explored = 0;
inline MOVE killer_moves[MAX_DEPTH][2];
inline int history_table[2][64][64];
inline std::chrono::time_point<std::chrono::steady_clock> start_time;
inline long long deadline = time_inf;

inline bool is_time_left() {
    const auto now = get_time::now();
    const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - start_time).count();
    return elapsed <= deadline;
}

int negamax(int8_t max_depth, int depth, int alpha, int beta, bool& time_up);
int quiescent_search(int depth, int alpha, int beta, bool& time_up);

inline void reset_search() {
    for (auto &killer_move : killer_moves) killer_move[0] = killer_move[1] = MOVE_NONE;
    for (int i = 0; i < 64; i++) {
        for (int j = 0; j < 64; j++) {
            history_table[0][i][j] = history_table[1][i][j] = 0;
        }
    }
}

inline int move_score(const MOVE m, const MOVE tt_move, int depth) {
    if (m == tt_move) return 1'000'000;
    if (is_promotion(m)) return 800'000 + promote_to(m);
    if (is_capture(m)) {
        const auto attack = type_of(piece_sq[move_src(m)]);
        const auto victim = move_type(m) == ENPASSANT ? PAWN : type_of(piece_sq[move_dst(m)]);
        return 100'000 + 10*victim - attack;
    }
    if (m == killer_moves[depth][0]) return 90'000;
    if (m == killer_moves[depth][1]) return 80'000;
    return history_table[to_move][move_src(m)][move_dst(m)];
}

#endif //CHESSMASTER_SEARCH_H
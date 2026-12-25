#ifndef CHESSMASTER_EVAL_H
#define CHESSMASTER_EVAL_H

#include "../Core/Board.h"

constexpr int INF = 1e6;
constexpr int CHECK_MATE = 5e4;
inline int value[5] = {100, 335, 330, 500, 900};

inline int evaluate() {
    int white_score = 0, black_score = 0;
    for (auto i = 0; i < 5; i++) {
        white_score += value[static_cast<PIECE_TYPE>(i)] * popcount(pieces_pos[i]);
        black_score += value[static_cast<PIECE_TYPE>(i)] * popcount(pieces_pos[i + 6]);
    }
    return to_move == WHITE ? white_score - black_score : black_score - white_score;
}

#endif //CHESSMASTER_EVAL_H
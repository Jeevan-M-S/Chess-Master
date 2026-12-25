#ifndef CHESSMASTER_EVAL_H
#define CHESSMASTER_EVAL_H

#include "../Core/Board.h"
#include <algorithm>

constexpr int INF = 1e6;
constexpr int CHECK_MATE = 5e4;
constexpr int MAX_DEPTH = 128;
constexpr int MAX_PHASE = 24;
inline int PHASE_WEIGHT[6] = {0, 1, 1, 2, 4, 0};
inline int mg_value[6] = {100, 335, 330, 500, 900, 0};
inline int eg_value[6] = {135, 275, 305, 550, 1000, 0};
inline int mg_pc_str[6][64];
inline int eg_pc_str[6][64];

inline void init_eval() {
    for (int sq = 0; sq < 64; sq++) {
        const auto row = row_of(sq), col = col_of(sq), adv = 7 - row;
        const auto file_center = std::min(col, 7 - col), row_center = std::min(row, 7 - row);

        mg_pc_str[0][sq] = 8*file_center + 5*(adv >= 3) + 10*(adv <= 4);
        eg_pc_str[0][sq] = 8*file_center + 5*(adv >= 3) + 10*(adv >= 4) + 25*(adv >= 5) + 35*(adv >= 6);

        mg_pc_str[1][sq] = eg_pc_str[1][sq] = 6*(file_center + row_center);

        mg_pc_str[2][sq] = eg_pc_str[2][sq] = 6*(file_center + row_center) - 15*(adv == 0);

        mg_pc_str[3][sq] = eg_pc_str[3][sq] = 3*file_center + 15*(adv == 6);

        mg_pc_str[4][sq] = -row_center;
        eg_pc_str[4][sq] = row_center + file_center;

        mg_pc_str[5][sq] = -10*(adv > 0) + 25*(sq == G1 or sq == C1) + 15*(sq == H1 or sq == B1);
        eg_pc_str[5][sq] = 10*(file_center + row_center);
    }
}

inline int evaluate() {
    int mg_score = 0, eg_score = 0, phase = 0;
    for (int i = 0; i < 6; i++) {
        auto mask = pieces_pos[i];
        while (mask) {
            const auto sq = pop_lsb(mask);
            mg_score += mg_value[i] + mg_pc_str[i][sq];
            eg_score += eg_value[i] + eg_pc_str[i][sq];
            phase += PHASE_WEIGHT[i];
        }
        mask = pieces_pos[i + 6];
        while (mask) {
            const auto sq = pop_lsb(mask) ^ 0b111000;
            mg_score -= mg_value[i] + mg_pc_str[i][sq];
            eg_score -= eg_value[i] + eg_pc_str[i][sq];
            phase += PHASE_WEIGHT[i];
        }
    }
    phase = std::min(phase, MAX_PHASE);
    const auto score = (mg_score*phase + eg_score*(MAX_PHASE - phase))/MAX_PHASE;
    return to_move == WHITE ? score : -score;
}

#endif //CHESSMASTER_EVAL_H
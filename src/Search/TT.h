#ifndef CHESSMASTER_TT_H
#define CHESSMASTER_TT_H

#include "../Core/Types.h"
#include "../Evaluation/Eval.h"
#include <vector>
#include <algorithm>

enum TT_FLAG : uint8_t {
    TT_FLAG_NONE = 0,
    TT_EXACT = 1,
    TT_LOWER = 2,
    TT_UPPER = 4,
};

struct TT_ENTRY {
    U64 hash = 0;
    int score = 0;
    MOVE best_move = MOVE_NONE;
    int8_t rem_depth = 0;
    TT_FLAG flag = TT_FLAG_NONE;
};

constexpr size_t TABLE_SIZE = 1 << 21;
inline std::vector<TT_ENTRY> table(TABLE_SIZE);

inline void reset_table() { std::ranges::fill(table, TT_ENTRY()); }
inline int score_to_tt(const int score, const int depth) {
    constexpr auto THRESHOLD = CHECK_MATE - MAX_DEPTH;
    if (score >= THRESHOLD) return score + depth;
    if (score <= -THRESHOLD) return score - depth;
    return score;
}
inline int tt_to_score(const int score, const int depth) {
    constexpr auto THRESHOLD = CHECK_MATE - MAX_DEPTH;
    if (score >= THRESHOLD) return score - depth;
    if (score <= -THRESHOLD) return score + depth;
    return score;
}
inline void store_state(const U64 curr_hash, const int8_t rem_depth, const int depth, const int score, const TT_FLAG flag, const MOVE m) {
    TT_ENTRY &entry = table[curr_hash & (TABLE_SIZE - 1)];
    if (entry.hash != curr_hash or entry.rem_depth <= rem_depth) {
        entry.rem_depth = rem_depth;
        entry.score = score_to_tt(score, depth);
        entry.flag = flag;
        if (m != MOVE_NONE or curr_hash != entry.hash) entry.best_move = m;
        entry.hash = curr_hash;
    }
}
inline bool probe_tt(const U64 curr_hash, const int rem_depth, const int depth, const int alpha, const int beta, int& score, MOVE& m) {
    const TT_ENTRY& entry = table[curr_hash & (TABLE_SIZE - 1)];
    if (entry.hash != curr_hash or entry.flag == TT_FLAG_NONE) return false;
    m = entry.best_move;
    if (entry.rem_depth < rem_depth) return false;
    const int entry_score = tt_to_score(entry.score, depth);
    if (entry.flag == TT_EXACT) { score = entry_score; return true; }
    if (entry.flag == TT_LOWER and entry_score >= beta) { score = entry_score; return true; }
    if (entry.flag == TT_UPPER and entry_score <= alpha) { score = entry_score; return true; }
    return false;
}


#endif //CHESSMASTER_TT_H
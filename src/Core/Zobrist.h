#ifndef CHESSMASTER_ZOBRIST_H
#define CHESSMASTER_ZOBRIST_H

#include <random>
#include "Types.h"

inline U64 turn_key = 0;
inline U64 piece_keys[12][64]{};
inline U64 castling_keys[16]{};
inline U64 enpassant_keys[8]{};

inline void init_zobrist() {
    constexpr int seed = 35;
    auto gen = std::mt19937_64(seed);
    turn_key = gen();
    for (auto & piece_key : piece_keys) for (auto &j : piece_key) j = gen();
    for (auto &castling_key : castling_keys) castling_key = gen();
    for (auto &enpassant_key : enpassant_keys) enpassant_key = gen();
}

#endif //CHESSMASTER_ZOBRIST_H
#ifndef CHESSMASTER_ATTACKS_H
#define CHESSMASTER_ATTACKS_H
#include "Types.h"

inline U64 pawn_attacks[COLOR_TOTAL][64]{};
inline U64 knight_attacks[64]{};
inline U64 king_attacks[64]{};

inline U64 file_masks[64]{};
inline U64 diagonal_masks[64]{};
inline U64 anti_diagonal_masks[64]{};
inline uint8_t rank_attacks[8][256]{};

void init_attacks();
constexpr U64 flip_vertical(const U64 mask) { return _byteswap_uint64(mask); }
constexpr U64 hyperbola_attacks(const int sq, const U64 occ, const U64 mask) {
    const U64 s = 1ULL << sq;
    const U64 o = occ & mask;
    const auto fwd = o - (s << 1);
    const auto bwd = flip_vertical(flip_vertical(o) - (flip_vertical(s) << 1));
    return (fwd ^ bwd) & mask;
}
inline U64 rank_attack(const int sq, const U64 occ) {
    const auto shift = sq & ~7;
    const auto col = col_of(sq);
    const auto row_mask = (occ >> shift) & 0xFF;
    return static_cast<U64>(rank_attacks[col][row_mask]) << shift;
}
inline U64 bishop_attacks(const int sq, const U64 occ) {
    return hyperbola_attacks(sq, occ, diagonal_masks[sq]) | hyperbola_attacks(sq, occ, anti_diagonal_masks[sq]);
}
inline U64 rook_attacks(const int sq, const U64 occ) {
    return hyperbola_attacks(sq, occ, file_masks[sq]) | rank_attack(sq, occ);
}
inline U64 queen_attacks(const int sq, const U64 occ) {
    return bishop_attacks(sq, occ) | rook_attacks(sq, occ);
}

#endif //CHESSMASTER_ATTACKS_H
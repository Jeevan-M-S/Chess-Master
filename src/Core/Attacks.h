#ifndef CHESSMASTER_ATTACKS_H
#define CHESSMASTER_ATTACKS_H
#include "Board.h"

inline U64 pawn_attacks[COLOR_TOTAL][64]{};
inline U64 knight_attacks[64]{};
inline U64 king_attacks[64]{};

inline U64 file_masks[64]{};
inline U64 diagonal_masks[64]{};
inline U64 anti_diagonal_masks[64]{};
inline uint8_t rank_attacks[8][256]{};

inline void init_attacks() {
    for (int sq = 0; sq < 64; sq++) {
        const U64 bit = 1ULL << sq;
        pawn_attacks[0][sq] = ((bit >> 7) & ~FILE_A) | ((bit >> 9) & ~FILE_H);
        pawn_attacks[1][sq] = ((bit << 7) & ~FILE_H) | ((bit << 9) & ~FILE_A);

        knight_attacks[sq] = ((bit >> 17) & ~FILE_H) | ((bit >> 15) & ~FILE_A);
        knight_attacks[sq] |= ((bit >> 10) & ~FILE_GH) | ((bit >> 6) & ~FILE_AB);
        knight_attacks[sq] |= ((bit << 6) & ~FILE_GH) | ((bit << 10) & ~FILE_AB);
        knight_attacks[sq] |= ((bit << 15) & ~FILE_H) | ((bit << 17) & ~FILE_A);

        king_attacks[sq] = ((bit >> 1) & ~FILE_H) | ((bit << 1) & ~FILE_A);
        king_attacks[sq] |= ((bit >> 9) & ~FILE_H) | ((bit >> 7) & ~FILE_A);
        king_attacks[sq] |= ((bit << 7) & ~FILE_H) | ((bit << 9) & ~FILE_A);
        king_attacks[sq] |= (bit >> 8) | (bit << 8);
    }

    for (int sq = 0; sq < 64; sq++) {
        for (int sq2 = 0; sq2 < 64; sq2++) {
            if (sq == sq2) continue;
            if (col_of(sq) == col_of(sq2)) file_masks[sq] |= 1ULL << sq2;
            if (row_of(sq) - col_of(sq) == row_of(sq2) - col_of(sq2)) diagonal_masks[sq] |= 1ULL << sq2;
            if (row_of(sq) + col_of(sq) == row_of(sq2) + col_of(sq2)) anti_diagonal_masks[sq] |= 1ULL << sq2;
        }
    }

    for (int col = 0; col < 8; col++) {
        for (int occ = 0; occ < 256; occ++) {
            for (int c1 = col + 1; c1 < 8; c1++) {
                rank_attacks[col][occ] |= 1 << c1;
                if (occ & (1 << c1)) break;
            }
            for (int c2 = col - 1; c2 >= 0; c2--) {
                rank_attacks[col][occ] |= 1 << c2;
                if (occ & (1 << c2)) break;
            }
        }
    }
}
constexpr U64 flip_vertical(const U64 mask) { return __builtin_bswap64(mask); }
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

inline bool is_attacked(const int sq, const COLOR atkr) {
    if (pawn_attacks[flip_color(atkr)][sq] & pieces_pos[make_piece(atkr, PAWN)]) return true;
    if (knight_attacks[sq] & pieces_pos[make_piece(atkr, KNIGHT)]) return true;
    if (king_attacks[sq] & pieces_pos[make_piece(atkr, KING)]) return true;
    if (bishop_attacks(sq, board_pos) & (pieces_pos[make_piece(atkr, BISHOP)] |
        pieces_pos[make_piece(atkr, QUEEN)])) return true;
    if (rook_attacks(sq, board_pos) & (pieces_pos[make_piece(atkr, ROOK)] |
        pieces_pos[make_piece(atkr, QUEEN)])) return true;
    return false;
}

inline bool in_check(const COLOR c) { return is_attacked(lsb(pieces_pos[make_piece(c, KING)]), flip_color(c)); }

#endif //CHESSMASTER_ATTACKS_H
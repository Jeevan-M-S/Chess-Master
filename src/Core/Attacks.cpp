#include "Attacks.h"

void init_attacks() {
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
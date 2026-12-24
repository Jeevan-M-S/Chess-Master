#ifndef CHESSMASTER_BOARD_H
#define CHESSMASTER_BOARD_H

#include <map>
#include <string>
#include "Types.h"
#include "Zobrist.h"

inline U64 board_pos = 0;
inline U64 color_pos[2]{};
inline U64 pieces_pos[12]{};
inline PIECE piece_sq[64]{};
inline COLOR to_move = WHITE;
inline int castling_rights = 0;
inline SQUARE enpassant = SQ_NONE;
inline int half_move_clock = 0;
inline int move_number = 0;
inline U64 hash = 0;

struct StateInfo {
    PIECE captured;
    int castling_rights;
    SQUARE enpassant;
    int half_move_clock;
    U64 hash;
};

inline StateInfo history[1024]{};
inline int hist_idx = 0;

inline bool is_occupied(const int sq) { return piece_sq[sq] != PIECE_NONE; }

inline void put_piece(const PIECE pc, const int sq) {
    if (pc == PIECE_NONE) return;
    board_pos |= 1ULL << sq;
    color_pos[color_of(pc)] |= 1ULL << sq;
    piece_sq[sq] = pc;
    pieces_pos[pc] |= 1ULL << sq;
    hash ^= piece_keys[pc][sq];
}

inline void remove_piece(const int sq) {
    const U64 bit = 1ULL << sq;
    const auto pc = piece_sq[sq];
    if (pc == PIECE_NONE) return;
    board_pos &= ~bit;
    color_pos[color_of(pc)] &= ~bit;
    piece_sq[sq] = PIECE_NONE;
    pieces_pos[pc] &= ~bit;
    hash ^= piece_keys[pc][sq];
}

inline void clear_board() {
    board_pos = 0;
    color_pos[0] = 0;
    color_pos[1] = 0;
    for (auto &i : pieces_pos) i = 0;
    for (auto &i : piece_sq) i = PIECE_NONE;
    to_move = WHITE;
    castling_rights = 0;
    enpassant = SQ_NONE;
    half_move_clock = 0;
    move_number = 0;
    hist_idx = 0;
    hash = 0;
}

inline void compute_hash() {
    hash = 0;
    if (to_move == BLACK) hash ^= turn_key;
    for (int sq = 0; sq < 64; sq++) {
        if (piece_sq[sq] == PIECE_NONE) continue;
        hash ^= piece_keys[piece_sq[sq]][sq];
    }
    hash ^= castling_keys[castling_rights];
    if (enpassant != SQ_NONE) hash ^= enpassant_keys[col_of(enpassant)];
}

inline void load_fen(const std::string &s) {
    clear_board();
    std::map<char, PIECE> pieces = {
        {'P', make_piece(WHITE, PAWN)},
        {'N', make_piece(WHITE, KNIGHT)},
        {'B', make_piece(WHITE, BISHOP)},
        {'R', make_piece(WHITE, ROOK)},
        {'Q', make_piece(WHITE, QUEEN)},
        {'K', make_piece(WHITE, KING)},
        {'p', make_piece(BLACK, PAWN)},
        {'n', make_piece(BLACK, KNIGHT)},
        {'b', make_piece(BLACK, BISHOP)},
        {'r', make_piece(BLACK, ROOK)},
        {'q', make_piece(BLACK, QUEEN)},
        {'k', make_piece(BLACK, KING)},
    };

    std::map<char, CASTLING_RIGHTS> castling = {
        {'K', W_K},
        {'Q', W_Q},
        {'k', B_K},
        {'q', B_Q}
    };

    int sq = 0; size_t i = 0;
    while (i < s.length()) {
        auto c = s[i++];
        if ('0' < c and c < '9') sq += c - '0';
        else if (pieces.contains(c)) put_piece(pieces[c], sq++);
        else if (c == ' ') break;
    }

    to_move = s[i] == 'w' ? WHITE : BLACK; i += 2;

    while (i < s.length()) {
        const auto c = s[i++];
        if (c == '-') continue;
        if (c == ' ') break;
        castling_rights |= castling[c];
    }

    if (i < s.length() and s[i] != '-') {
        const auto file = s[i++] - 'a', rank = '8' - s[i++];
        enpassant = static_cast<SQUARE>(get_sq(rank, file));
        i++;
    }
    else i += 2;

    while (i < s.length() and s[i] != ' ') {
        half_move_clock *= 10;
        half_move_clock += s[i++] - '0';
    }
    i++;

    while (i < s.length()) {
        move_number *= 10;
        move_number += s[i++] - '0';
    }

    compute_hash();
}

inline void init_board() { load_fen("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"); }

#endif //CHESSMASTER_BOARD_H
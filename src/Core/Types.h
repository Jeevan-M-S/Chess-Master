#ifndef CHESS_MASTER_TYPES_H
#define CHESS_MASTER_TYPES_H

#include <bit>
#include <cassert>
#include <cstdint>
#include <initializer_list>
using U64 = uint64_t;

enum SQUARE {
    A8 =  0, B8 =  1, C8 =  2, D8 =  3, E8 =  4, F8 =  5, G8 =  6, H8 =  7,
    A7 =  8, B7 =  9, C7 = 10, D7 = 11, E7 = 12, F7 = 13, G7 = 14, H7 = 15,
    A6 = 16, B6 = 17, C6 = 18, D6 = 19, E6 = 20, F6 = 21, G6 = 22, H6 = 23,
    A5 = 24, B5 = 25, C5 = 26, D5 = 27, E5 = 28, F5 = 29, G5 = 30, H5 = 31,
    A4 = 32, B4 = 33, C4 = 34, D4 = 35, E4 = 36, F4 = 37, G4 = 38, H4 = 39,
    A3 = 40, B3 = 41, C3 = 42, D3 = 43, E3 = 44, F3 = 45, G3 = 46, H3 = 47,
    A2 = 48, B2 = 49, C2 = 50, D2 = 51, E2 = 52, F2 = 53, G2 = 54, H2 = 55,
    A1 = 56, B1 = 57, C1 = 58, D1 = 59, E1 = 60, F1 = 61, G1 = 62, H1 = 63,
    SQ_NONE = 64
};

constexpr U64 FILE_A = 0x0101010101010101ULL;
constexpr U64 FILE_H = 0x8080808080808080ULL;
constexpr U64 FILE_AB = FILE_A | (FILE_A << 1);
constexpr U64 FILE_GH = FILE_H | (FILE_H >> 1);
constexpr U64 RANK_1 = 0xFF00000000000000ULL;
constexpr U64 RANK_2 = RANK_1 >> 8;
constexpr U64 RANK_8 = 0x00000000000000FFULL;
constexpr U64 RANK_7 = RANK_8 << 8;

constexpr U64 sq_bit(const int sq) { return 1ULL << sq; }
constexpr int lsb(const U64 sq) { assert(sq > 0); return std::countr_zero(sq); }
constexpr int pop_lsb(U64 &sq) { const auto res = lsb(sq); sq &= sq - 1; return res; }
constexpr int popcount(const U64 sq) { return std::popcount(sq); }

constexpr int row_of(const int sq) { return sq >> 3; }
constexpr int col_of(const int sq) { return sq & 7; }
constexpr  int get_sq(const int row, const int col) { return (row << 3) | col; }

enum COLOR {
    WHITE = 0,
    BLACK = 1
};
constexpr int COLOR_TOTAL = 2;

constexpr COLOR flip_color(const COLOR c) { return static_cast<COLOR>(c ^ 1); }

enum PIECE_TYPE {
    PAWN = 0,
    KNIGHT = 1,
    BISHOP = 2,
    ROOK = 3,
    QUEEN = 4,
    KING = 5,
    PIECE_TYPE_NONE = 6
};
constexpr int PIECE_TYPE_TOTAL = 6;

enum PIECE {
    W_PAWN = 0,
    W_KNIGHT = 1,
    W_BISHOP = 2,
    W_ROOK = 3,
    W_QUEEN = 4,
    W_KING = 5,
    B_PAWN = 6,
    B_KNIGHT = 7,
    B_BISHOP = 8,
    B_ROOK = 9,
    B_QUEEN = 10,
    B_KING = 11,
    PIECE_NONE = 12
};

constexpr PIECE make_piece(const COLOR clr, const PIECE_TYPE type) { return static_cast<PIECE>(clr * 6 + type); }
constexpr COLOR color_of(const PIECE pc) { return static_cast<COLOR>(pc >= 6); }
constexpr PIECE_TYPE type_of(const PIECE pc) { return static_cast<PIECE_TYPE>(pc % 6); }

enum CASTLING_RIGHTS {
    W_K = 1,
    W_Q = 2,
    B_K = 4,
    B_Q = 8,
};

constexpr int CASTLING_SQUARES[64] = {
    0b0111, 0b1111, 0b1111, 0b1111, 0b0011, 0b1111, 0b1111, 0b1011,
    0b1111, 0b1111, 0b1111, 0b1111, 0b1111, 0b1111, 0b1111, 0b1111,
    0b1111, 0b1111, 0b1111, 0b1111, 0b1111, 0b1111, 0b1111, 0b1111,
    0b1111, 0b1111, 0b1111, 0b1111, 0b1111, 0b1111, 0b1111, 0b1111,
    0b1111, 0b1111, 0b1111, 0b1111, 0b1111, 0b1111, 0b1111, 0b1111,
    0b1111, 0b1111, 0b1111, 0b1111, 0b1111, 0b1111, 0b1111, 0b1111,
    0b1111, 0b1111, 0b1111, 0b1111, 0b1111, 0b1111, 0b1111, 0b1111,
    0b1101, 0b1111, 0b1111, 0b1111, 0b1100, 0b1111, 0b1111, 0b1110,
};

typedef uint16_t MOVE;
constexpr MOVE MOVE_NONE = 0;

enum MOVE_TYPE {
    NORMAL = 0,
    PAWN_DOUBLE_PUSH = 1,
    KING_CASTLE = 2,
    QUEEN_CASTLE = 3,
    CAPTURE = 4,
    ENPASSANT = 5,
    PROMOTION = 8,
};

constexpr int encode_move_type(const std::initializer_list<MOVE_TYPE> types, const PIECE_TYPE promote_to = PIECE_TYPE_NONE) {
    int res = promote_to == PIECE_TYPE_NONE ? 0 : promote_to - 1;
    for (const auto t : types) { res |= t; }
    return res;
}
constexpr MOVE encode_move(const int src, const int dst, const int tp) { return src | (dst << 6) | (tp << 12); }
constexpr int move_src(const MOVE m) { return m & 0b111111; }
constexpr int move_dst(const MOVE m) { return (m >> 6) & 0b111111; }
constexpr bool is_capture(const MOVE m) { return m & (1 << 14); }
constexpr bool is_promotion(const MOVE m) { return m & (1 << 15); }
constexpr MOVE_TYPE move_type(const MOVE m) {
    if (is_promotion(m)) return PROMOTION;
    return static_cast<MOVE_TYPE>(m >> 12);
}
constexpr PIECE_TYPE promote_to(const MOVE m) { assert(is_promotion(m));
    return static_cast<PIECE_TYPE>(((m >> 12) & 3) + 1); }

struct Move_List {
    MOVE moves[256]{};
    int count = 0;

    [[nodiscard]] int size() const { return count; }
    void push_back(const MOVE m) { assert(count < 256); moves[count++] = m; }
    MOVE* begin() { return &moves[0]; }
    [[nodiscard]] const MOVE* begin() const { return &moves[0]; }
    MOVE* end() { return &moves[count]; }
    [[nodiscard]] const MOVE* end() const { return &moves[count]; }
    MOVE operator[](const int i) const { assert(0 <= i and i < count); return moves[i]; }
    void clear() { count = 0; }
};

#endif //CHESS_MASTER_TYPES_H
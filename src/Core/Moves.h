#ifndef CHESSMASTER_MOVES_H
#define CHESSMASTER_MOVES_H

#include "Board.h"


inline void move_piece(const int src, const int dst) {
    const auto pc = piece_sq[src];
    assert(pc != PIECE_NONE);
    const U64 change = (1ULL << src) | (1ULL << dst);
    board_pos ^= change;
    color_pos[color_of(pc)] ^= change;
    pieces_pos[pc] ^= change;
    piece_sq[src] = PIECE_NONE;
    piece_sq[dst] = pc;
    hash ^= piece_keys[pc][dst] ^ piece_keys[pc][src];
}

inline void make_move(const MOVE m) {
    if (m == MOVE_NONE) return;

    StateInfo current_state = {
        .captured = PIECE_NONE, .castling_rights = castling_rights, .enpassant = enpassant,
        .half_move_clock = half_move_clock, .hash = hash
    };

    const auto src = move_src(m), dst = move_dst(m);
    const auto pc = piece_sq[src];
    assert(pc != PIECE_NONE);

    if (type_of(pc) == PAWN or is_capture(m)) half_move_clock = 0;
    else half_move_clock++;

    hash ^= castling_keys[castling_rights];
    if (enpassant != SQ_NONE) hash ^= enpassant_keys[col_of(enpassant)];
    enpassant = SQ_NONE;

    switch (move_type(m)) {
        case PAWN_DOUBLE_PUSH: {
            move_piece(src, dst);
            enpassant = static_cast<SQUARE>((src + dst)/2);
            hash ^= enpassant_keys[col_of(enpassant)];
            break;
        }
        case KING_CASTLE: {
            move_piece(src, dst);
            if (to_move == WHITE) move_piece(63, 61);
            else move_piece(7, 5);
            break;
        }
        case QUEEN_CASTLE: {
            move_piece(src, dst);
            if (to_move == WHITE) move_piece(56, 59);
            else move_piece(0, 3);
            break;
        }
        case CAPTURE: {
            current_state.captured = piece_sq[dst];
            remove_piece(dst);
            move_piece(src, dst);
            break;
        }
        case ENPASSANT: {
            const int cap_sqr = dst + 8*(to_move == WHITE ? 1 : -1);
            current_state.captured = piece_sq[cap_sqr];
            remove_piece(cap_sqr);
            move_piece(src, dst);
            break;
        }
        case PROMOTION: {
            const auto promoted_pc = promote_to(m);
            remove_piece(src);
            if (is_capture(m)) {
                current_state.captured = piece_sq[dst];
                remove_piece(dst);
            }
            put_piece(make_piece(to_move, promoted_pc), dst);
            break;
        }
        case NORMAL: {
            move_piece(src, dst);
            break;
        }
    }
    castling_rights = castling_rights & CASTLING_SQUARES[src] & CASTLING_SQUARES[dst];
    hash ^= castling_keys[castling_rights];
    history[hist_idx++] = current_state;
    if (to_move == BLACK) move_number++;
    to_move = flip_color(to_move);
    hash ^= turn_key;
}

inline void undo_move(const MOVE m) {
    if (m == MOVE_NONE) return;
    const auto state = history[--hist_idx];
    to_move = flip_color(to_move);
    castling_rights = state.castling_rights;
    enpassant = state.enpassant;
    half_move_clock = state.half_move_clock;

    const auto src = move_src(m), dst = move_dst(m);

    switch (move_type(m)) {
        default: {
            move_piece(dst, src);
            break;
        }
        case KING_CASTLE: {
            move_piece(dst, src);
            if (to_move == WHITE) move_piece(61, 63);
            else move_piece(5, 7);
            break;
        }
        case QUEEN_CASTLE: {
            move_piece(dst, src);
            if (to_move == WHITE) move_piece(59, 56);
            else move_piece(3, 0);
            break;
        }
        case CAPTURE: {
            move_piece(dst, src);
            put_piece(state.captured, dst);
            break;
        }
        case ENPASSANT: {
            const auto cap_sq = dst + 8*(to_move == WHITE ? 1 : -1);
            move_piece(dst, src);
            put_piece(state.captured, cap_sq);
            break;
        }
        case PROMOTION: {
            remove_piece(dst);
            put_piece(state.captured, dst);
            put_piece(make_piece(to_move, PAWN), src);
            break;
        }
    }

    hash = state.hash;
    if (to_move == BLACK) move_number--;
}

#endif //CHESSMASTER_MOVES_H
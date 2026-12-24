#include "MoveGen.h"
#include "../Core/Attacks.h"

template <bool CAPTURES_ONLY>
void generate_moves(Move_List &move_list) {
    const auto opp_clr = flip_color(to_move);
    const auto pawns = pieces_pos[make_piece(to_move, PAWN)];
    const auto sign = to_move == WHITE ? 1 : -1;
    const U64 push = ~board_pos & (to_move == WHITE ? pawns >> 8 : pawns << 8);
    if constexpr (!CAPTURES_ONLY) {
        U64 normal_push = push & ~(to_move == WHITE ? RANK_8 : RANK_1);
        while (normal_push) {
            const auto sq = pop_lsb(normal_push);
            move_list.push_back(encode_move(sq + 8*sign, sq, NORMAL));
        }

        U64 double_push = ~board_pos & (to_move == WHITE ? (push >> 8) & (RANK_2 >> 16) : (push << 8) & (RANK_7 << 16));
        while (double_push) {
            const auto sq = pop_lsb(double_push);
            move_list.push_back(encode_move(sq + 16*sign, sq, PAWN_DOUBLE_PUSH));
        }
    }
    auto promo = push & (to_move == WHITE ? RANK_8 : RANK_1);
    while (promo) {
        const auto sq = pop_lsb(promo);
        for (const auto pc : {KNIGHT, BISHOP, ROOK, QUEEN})
            move_list.push_back(encode_move(sq + 8*sign, sq, encode_move_type({PROMOTION}, pc)));
    }

    const auto opp = color_pos[opp_clr];
    auto captures = opp & (to_move == WHITE ? (pawns >> 9) & ~FILE_H : (pawns << 9) & ~FILE_A);
    while (captures) {
        const auto sq = pop_lsb(captures);
        const auto tp = row_of(sq) % 7 ? CAPTURE : PROMOTION;
        if (tp == PROMOTION) {
            for (const auto pc : {KNIGHT, BISHOP, ROOK, QUEEN})
                move_list.push_back(encode_move(sq + 9*sign, sq, encode_move_type({CAPTURE, PROMOTION}, pc)));
        }
        else move_list.push_back(encode_move(sq + 9*sign, sq, tp));
    }
    captures = opp & (to_move == WHITE ? (pawns >> 7) & ~FILE_A : (pawns << 7) & ~FILE_H);
    while (captures) {
        const auto sq = pop_lsb(captures);
        const auto tp = row_of(sq) % 7 ? CAPTURE : PROMOTION;
        if (tp == PROMOTION) {
            for (const auto pc : {KNIGHT, BISHOP, ROOK, QUEEN})
                move_list.push_back(encode_move(sq + 7*sign, sq, encode_move_type({CAPTURE, PROMOTION}, pc)));
        }
        else move_list.push_back(encode_move(sq + 7*sign, sq, tp));
    }

    if (enpassant != SQ_NONE) {
        auto enp_mask = pawn_attacks[opp_clr][enpassant] & pawns;
        while (enp_mask) {
            const auto sq = pop_lsb(enp_mask);
            move_list.push_back(encode_move(sq, enpassant, ENPASSANT));
        }
    }

    auto gather_attacks = [&move_list](const U64 MASK, const MOVE_TYPE tp) {
        auto pieces = pieces_pos[make_piece(to_move, KNIGHT)];
        while (pieces) {
            const auto src = pop_lsb(pieces);
            auto mask = knight_attacks[src] & MASK;
            while (mask) {
                const auto dst = pop_lsb(mask);
                move_list.push_back(encode_move(src, dst, tp));
            }
        }

        pieces = pieces_pos[make_piece(to_move, KING)];
        while (pieces) {
            const auto src = pop_lsb(pieces);
            auto mask = king_attacks[src] & MASK;
            while (mask) {
                const auto dst = pop_lsb(mask);
                move_list.push_back(encode_move(src, dst, tp));
            }
        }

        pieces = pieces_pos[make_piece(to_move, BISHOP)] | pieces_pos[make_piece(to_move, QUEEN)];
        while (pieces) {
            const auto src = pop_lsb(pieces);
            auto mask = bishop_attacks(src, board_pos) & MASK;
            while (mask) {
                const auto dst = pop_lsb(mask);
                move_list.push_back(encode_move(src, dst, tp));
            }
        }

        pieces = pieces_pos[make_piece(to_move, ROOK)] | pieces_pos[make_piece(to_move, QUEEN)];
        while (pieces) {
            const auto src = pop_lsb(pieces);
            auto mask = rook_attacks(src, board_pos) & MASK;
            while (mask) {
                const auto dst = pop_lsb(mask);
                move_list.push_back(encode_move(src, dst, tp));
            }
        }
    };

    gather_attacks(color_pos[opp_clr], CAPTURE);

    if constexpr (!CAPTURES_ONLY) {
        gather_attacks(~board_pos, NORMAL);
        if (!in_check(to_move)) {
            const bool kingside = (to_move == WHITE ? W_K : B_K) & castling_rights;
            auto [src, dst] = to_move == WHITE ?
                std::make_pair(E1, G1) : std::make_pair(E8, G8);
            auto [sq1, sq2] = to_move == WHITE ?
                std::make_pair(F1, G1) : std::make_pair(F8, G8);
            if (kingside and !is_occupied(sq1) and !is_occupied(sq2) and
                !is_attacked(sq1, opp_clr) and !is_attacked(sq2, opp_clr)) {
                move_list.push_back(encode_move(src, dst, KING_CASTLE));
            }

            const bool queenside = (to_move == WHITE ? W_Q : B_Q) & castling_rights;
            dst = to_move == WHITE ? C1 : C8;
            std::tie(sq1, sq2) = to_move == WHITE ? std::make_pair(D1, B1) : std::make_pair(D8, B8);
            if (queenside and !is_occupied(sq1) and !is_occupied(sq2) and !is_occupied(dst)
                and !is_attacked(sq1, opp_clr) and !is_attacked(dst, opp_clr)) {
                move_list.push_back(encode_move(src, dst, QUEEN_CASTLE));
            }
        }
    }
}

template void generate_moves<true>(Move_List &move_list);
template void generate_moves<false>(Move_List &move_list);

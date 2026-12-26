#include "Search.h"
#include "../Move-Generation/MoveGen.h"
#include "../Core/Attacks.h"
#include "TT.h"
#include <algorithm>


int negamax(const int8_t max_depth, const int depth, int alpha, const int beta, bool& time_up) {
    if ((nodes_explored & 4095) == 0 and !is_time_left()) time_up = true;
    if (depth and time_up) return 0;
    nodes_explored++;
    if (depth >= MAX_DEPTH) return evaluate();
    if (max_depth <= 0) return quiescent_search(depth, alpha, beta, time_up);
    if (depth > 0) {
        if (half_move_clock >= 100) return 0;
        for (int i = 2; i <= std::min(hist_idx, half_move_clock); i += 2) {
            if (history[hist_idx - i].hash == hash) return 0;
        }
    }
    const auto pieces = pieces_pos[make_piece(to_move, KNIGHT)] | pieces_pos[make_piece(to_move, BISHOP)] |
        pieces_pos[make_piece(to_move, ROOK)] | pieces_pos[make_piece(to_move, QUEEN)];
    const int orig_alpha = alpha;
    int tt_score = 0; MOVE tt_move = MOVE_NONE;
    if (probe_tt(hash, max_depth, depth, alpha, beta, tt_score, tt_move)
        and depth > 0) return tt_score;
    if (depth > 0 and max_depth >= 3 and beta - alpha == 1 and pieces and !in_check(to_move) and evaluate() >= beta) {
        const auto en_passant_state = enpassant;
        const auto prev_hash = hash;
        to_move = flip_color(to_move);
        if (enpassant != SQ_NONE) {
            hash ^= enpassant_keys[col_of(enpassant)];
            enpassant = SQ_NONE;
        }
        hash ^= turn_key;
        const auto score = -negamax(static_cast<int8_t>(max_depth - 3), depth + 1, -beta, -alpha, time_up);
        hash = prev_hash;
        enpassant = en_passant_state;
        to_move = flip_color(to_move);
        if (time_up) return 0;
        if (score >= beta) return beta;
    }
    int legal_moves = 0;
    MOVE local_best_move = MOVE_NONE;
    const COLOR user = to_move;
    int best_score = -INF;
    Move_List mv_list;
    generate_moves(mv_list);
    bool is_in_check = in_check(to_move);
    int scores[256];
    for (int i = 0; i < mv_list.size(); i++) scores[i] = move_score(mv_list[i], tt_move, depth);
    for (int i = 0; i < mv_list.size(); i++) {
        int best_idx = i, max_move_score = scores[i];
        for (int j = i + 1; j < mv_list.size(); j++) {
            if (scores[j] > max_move_score) {
                max_move_score = scores[j];
                best_idx = j;
            }
        }
        std::swap(mv_list.moves[i], mv_list.moves[best_idx]);
        std::swap(scores[i], scores[best_idx]);
        const auto m = mv_list[i];
        make_move(m);
        if (!in_check(user)) {
            legal_moves++;
            int score;
            if (legal_moves == 1)
                score = -negamax(static_cast<int8_t>(max_depth - 1), depth + 1, -beta, -alpha, time_up);
            else {
                int R = 0;
                if (legal_moves >= 4 and max_depth >= 3 and !is_in_check and !is_capture(m) and !is_promotion(m)
                    and !in_check(to_move)) R = 1 + (legal_moves >= 10 and max_depth >= 5);
                score = -negamax(static_cast<int8_t>(max_depth - 1 - R), depth + 1, -1 - alpha, -alpha, time_up);
                if (!time_up and R > 0 and score > alpha)
                    score = -negamax(static_cast<int8_t>(max_depth - 1), depth + 1, -1 - alpha, -alpha, time_up);
                if (!time_up and alpha < score and score < beta)
                    score = -negamax(static_cast<int8_t>(max_depth - 1), depth + 1, -beta, -alpha, time_up);
            }
            if (!time_up) {
                best_score = std::max(best_score, score);
                if (score > alpha) {
                    alpha = score;
                    if (!depth) best_move = m;
                    local_best_move = m;
                }
            }
        }
        undo_move(m);
        if (time_up) return 0;
        if (alpha >= beta) {
            if (!is_capture(m) and !is_promotion(m)) {
                if (m != killer_moves[depth][0]) {
                    killer_moves[depth][1] = killer_moves[depth][0];
                    killer_moves[depth][0] = m;
                }
                history_table[to_move][move_src(m)][move_dst(m)] += max_depth*max_depth;
            }
            store_state(hash, max_depth, depth, best_score, TT_LOWER, m);
            return best_score;
        }
    }
    if (legal_moves) {
        const auto flag = best_score <= orig_alpha ? TT_UPPER : TT_EXACT;
        store_state(hash, max_depth, depth, best_score, flag, local_best_move);
        return best_score;
    }
    const auto final_score = in_check(user) ? -CHECK_MATE + depth : 0;
    store_state(hash, max_depth, depth, final_score, TT_EXACT, MOVE_NONE);
    return final_score;
}

int quiescent_search(const int depth, int alpha, const int beta, bool& time_up) {
    if ((nodes_explored & 4095) == 0 and !is_time_left()) time_up = true;
    if (depth and time_up) return 0;
    nodes_explored++;
    if (depth >= MAX_DEPTH) return evaluate();
    const COLOR user = to_move;
    const int curr_val = evaluate();
    int best_score = curr_val;
    if (curr_val >= beta) return curr_val;
    alpha = std::max(alpha, curr_val);
    Move_List mv_list;
    generate_moves<true>(mv_list);
    int scores[256];
    for (int i = 0; i < mv_list.size(); i++) scores[i] = move_score(mv_list[i], MOVE_NONE, depth);
    for (int i = 0; i < mv_list.size(); i++) {
        int best_idx = i, max_move_score = scores[i];
        for (int j = i + 1; j < mv_list.size(); j++) {
            if (scores[j] > max_move_score) {
                max_move_score = scores[j];
                best_idx = j;
            }
        }
        std::swap(mv_list.moves[i], mv_list.moves[best_idx]);
        std::swap(scores[i], scores[best_idx]);
        const auto m = mv_list[i];
        make_move(m);
        if (!in_check(user)) {
            auto score = -quiescent_search(depth + 1, -beta, -alpha, time_up);
            if (!time_up) {
                best_score = std::max(best_score, score);
                alpha = std::max(alpha, score);
            }
        }
        undo_move(m);
        if (time_up) return 0;
        if (alpha >= beta) return best_score;
    }
    return best_score;
}
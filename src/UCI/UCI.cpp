#include "UCI.h"

#include <iostream>
#include <sstream>
#include "../Core/Attacks.h"
#include "../Move-Generation/MoveGen.h"
#include "../Search/Search.h"
#include "../Search/TT.h"
using namespace std;

string move_to_uci(const MOVE m) {
    if (m == MOVE_NONE) return "0000";
    const auto src = move_src(m), dst = move_dst(m);
    const auto src_rank = row_of(src), dst_rank = row_of(dst);
    const auto src_file = 'a' + col_of(src), dst_file = 'a' + col_of(dst);
    auto move_string = static_cast<char>(src_file) + to_string(8 - src_rank);
    move_string += static_cast<char>(dst_file) + to_string(8 - dst_rank);
    if (is_promotion(m)) move_string += "nbrq"[promote_to(m) - 1];
    return move_string;
}

MOVE uci_to_move(const string& s) {
    const COLOR user = to_move;
    Move_List mv_list;
    generate_moves(mv_list);
    for (const auto m : mv_list) {
        if (move_to_uci(m) == s) {
            bool legal = false;
            make_move(m);
            if (!in_check(user)) legal = true;
            undo_move(m);
            if (legal) return m;
        }
    }
    return MOVE_NONE;
}

static void handle_position(istringstream &iss) {
    string s;
    while (iss >> s) {
        if (s == "startpos") init_board();
        else if (s == "fen") {
            string fen;
            for (int i = 0; i < 6; ++i) {
                iss >> s;
                fen += s + ' ';
            }
            load_fen(fen);
        }
        else if (s == "moves") {
            while (iss >> s) {
                const MOVE m = uci_to_move(s);
                if (m == MOVE_NONE) break;
                make_move(m);
            }
        }
    }
}

static void handle_go(istringstream &iss) {
    string s;
    while (iss >> s) {
        if (s == "depth") {
            int depth = 1; iss >> depth;
            nodes_explored = 0;
            best_move = MOVE_NONE;
            for (int i = 1; i <= depth; ++i) {
                const auto eval = negamax(i, 0, -INF, INF);
                int moves = (CHECK_MATE - abs(eval) + 1)/2;
                if (eval < 0) moves = -moves;
                string score = abs(eval) >= CHECK_MATE - MAX_DEPTH ? "score mate " + to_string(moves) : "score cp " + to_string(eval);
                cout << "info depth " << i << ' ' << score << " nodes " << nodes_explored << " pv " << move_to_uci(best_move) << endl;
            }
            cout << "bestmove " << move_to_uci(best_move) << endl;
        }
    }
}

void uci_loop() {
    string line;
    while (getline(cin, line)) {
        istringstream iss(line);
        string cmd; iss >> cmd;
        if (cmd == "uci") {
            cout << "id name Chess-Master" << endl;
            cout << "id author " << "Jeevan" << endl;
            cout << "uciok" << endl;
        }
        else if (cmd == "isready") cout << "readyok" << endl;
        else if (cmd == "ucinewgame") { init_board(); reset_table(); reset_search(); }
        else if (cmd == "position") handle_position(iss);
        else if (cmd == "go") handle_go(iss);
        else if (cmd == "quit") break;
    }
}

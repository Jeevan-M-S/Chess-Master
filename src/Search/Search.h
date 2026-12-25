#ifndef CHESSMASTER_SEARCH_H
#define CHESSMASTER_SEARCH_H

#include "../Evaluation/Eval.h"

inline MOVE best_move;
constexpr int MAX_DEPTH = 128;
inline U64 nodes_explored = 0;

int negamax(int max_depth, int depth, int alpha, int beta);

int quiescent_search(int depth, int alpha, int beta);

#endif //CHESSMASTER_SEARCH_H
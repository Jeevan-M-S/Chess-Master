#ifndef CHESSMASTER_MOVEGEN_H
#define CHESSMASTER_MOVEGEN_H

#include "../Core/Moves.h"

template <bool CAPTURES_ONLY = false>
void generate_moves(Move_List &move_list);

#endif //CHESSMASTER_MOVEGEN_H
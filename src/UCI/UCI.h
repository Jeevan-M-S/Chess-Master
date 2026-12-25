#ifndef CHESSMASTER_UCI_H
#define CHESSMASTER_UCI_H

#include <string>
#include "../Core/Types.h"

std::string move_to_uci(MOVE m);

MOVE uci_to_move(const std::string& s);

void uci_loop();

#endif //CHESSMASTER_UCI_H
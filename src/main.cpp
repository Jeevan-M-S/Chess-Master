#include "Core/Attacks.h"
#include "Core/Zobrist.h"
#include "UCI/UCI.h"
#include <iostream>
using namespace std;


int main() {
    init_zobrist();
    init_attacks();
    init_board();

    uci_loop();
    return 0;
}
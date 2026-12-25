#include "Core/Attacks.h"
#include "Core/Zobrist.h"
#include "UCI/UCI.h"
#include "Evaluation/Eval.h"
#include <iostream>
using namespace std;


int main() {
    init_zobrist();
    init_attacks();
    init_board();
    init_eval();

    uci_loop();
    return 0;
}
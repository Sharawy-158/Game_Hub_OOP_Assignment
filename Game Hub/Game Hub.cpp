#include "BoardGame_Framework.h"
#include "Memory_Tic_Tac_Toe.h"
#include "NumericalTicTacToe.h"
#include <iostream>

using namespace std;
using namespace bgf;

void play_Memory_Tic_Tac_Toe()
{
    auto ui = make_shared<Memory_Tic_Tac_Toe_UI>();
    auto board = make_shared<Memory_Tic_Tac_Toe_Board>();
    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Numerical_Tic_Tac_Toe()
{
    auto ui = make_shared<NumericalTicTacToeUI>();
    auto board = make_shared<NumericalTicTacToeBoard>();
    auto players = ui->setup_players();

    GameEngine<int> game(board, players, ui);
    game.run();
}

int main()
{
    while (true)
    {
        std::cout << "\n==============================\n"
                  << "   FCAI Board Games Menu\n"
                  << "==============================\n"
                  << "1. Memory Tic-Tac-Toe\n"
                  << "2. Numerical Tic-Tac-Toe\n"
                  << "0. Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0)
            break;

        switch (choice)
        {
        case 1:
            play_Memory_Tic_Tac_Toe();
            break;
        case 2:
            play_Numerical_Tic_Tac_Toe();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
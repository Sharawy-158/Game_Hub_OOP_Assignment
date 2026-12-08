#include "BoardGame_Framework.h"
#include "Memory_Tic_Tac_Toe.h"
#include "NumericalTicTacToe.h"
#include "infinite xo.h"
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

void play_Infinite_XO() {
    auto ui = std::make_shared<InifinteXO_ConsoleUI>();
    auto board = std::make_shared<InifinteXO_Board>();
    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

int main()
{
    while (true)
    {
        cout << "\n==============================\n"
                  << "   FCAI Board Games Menu\n"
                  << "==============================\n"
                  << "1. Memory Tic-Tac-Toe\n"
                  << "2. Numerical Tic-Tac-Toe\n"
                  << "3. Infinite X-O (3x3)\n"
                  << "0. Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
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
        case 3:
            play_Infinite_XO();
            break;
        default:
            cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}
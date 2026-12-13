#include "BoardGame_Framework.h"
#include "Memory_Tic_Tac_Toe.h"
#include "NumericalTicTacToe.h"
#include "Misere_Tic_Tac_Toe.h"
#include "Diamond_Tic_Tac_Toe.h"
#include "infinite xo.h"
#include "WORD XO.h"
#include "5 by 5 XO.h"
#include "SUS TicTacToe.h"
#include "Connect Four TicTacToe.h"
#include"four_by_four_Tic_Tac_Toe.h"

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

void play_Misere_Tic_Tac_Toe()
{
    auto ui = make_shared<Misere_Tic_Tac_Toe_UI>();
    auto board = make_shared<Misere_Tic_Tac_Toe_Board>();
    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Diamond_Tic_Tac_Toe()
{
    auto ui = make_shared<Diamond_Tic_Tac_Toe_UI>();
    auto board = make_shared<Diamond_Tic_Tac_Toe_Board>();
    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Infinity_Tic_Tac_Toe() {
    auto ui = std::make_shared<InifinteXO_ConsoleUI>();
    auto board = std::make_shared<InifinteXO_Board>();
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

void play_WORD_Tic_Tac_Toe() {
    auto ui = make_shared<WordXO_ConsoleUI>();
    auto board = make_shared<WordXO_Board>();
    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_fiveBYfive_Tic_Tac_Toe() {
    auto ui = make_shared<FiveBYFiveXO_ConsoleUI>();
    auto board = make_shared<FiveBYFiveXO_Board>();
    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_SUS_Tic_Tac_Toe()
{
	auto board = make_shared<SUSTicTacToeBoard>();
	auto UI = make_shared<SUSTicTacToeUI>();
	auto player = UI->setup_players();

	bgf::GameEngine <char> game(board, player, UI);
	game.run();
	cout << "Final score -> S: " << board->score_s << " | U: " << board->score_u << "\n";
}


<<<<<<< HEAD
void play_connect_four_Tic_Tac_Toe()
{
    	auto board = make_shared<ConnectFourTicTacToeBoard>();
	auto UI = make_shared<ConnectFourTicTacToeUI>();
	auto player = UI->setup_players();

	bgf::GameEngine <char> game(board, player, UI);

	game.run();
}
=======
void play_Pyramid_Tic_Tac_Toe()
{
    auto ui = std::make_shared<PyramidXO_ConsoleUI>();
    auto board = std::make_shared<PyramidXO_Board>();
    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_by_four_Tic_Tac_toe()
{

    auto ui = make_shared<Four_By_Four_UI>();
    auto board = make_shared<Four_By_Four_Board>();
    auto players = ui->setup_players();

    GameEngine<char>game(board, players, ui);
    game.run();
}


>>>>>>> fab7f9ccc1c342b6052e9934eff653ac5ee59a3e
int main()
{
    while (true)
    {
        cout << "\n==============================\n"
                  << "   FCAI Board Games Menu\n"
                  << "==============================\n"
                  << "1. SUS Tic Tac Toe\n"
                  << "2. Connect four Tic Tac Toe\n"
                  << "3. 5*5 Tic Tac Toe\n"
                  << "4. Word Tic Tac Toe\n"
                  << "5. Misere Tic Tac Toe\n"
                  << "6. Diamond Tic Tac Toe\n"
                  << "7. 4 by 4 Tic Tac Toe\n"
                  << "8. Pyramid Tic Tac Toe\n"
                  << "9. Numerical Tic-Tac-Toe\n"
                  << "10. Infinity Tic-Tac-Toe\n"
                  << "11. Memory Tic-Tac-Toe\n"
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
            play_SUS_Tic_Tac_Toe()
            break;
        case 2:
            play_connect_four_Tic_Tac_Toe();
            break;
        case 3:
            play_fiveBYfive_Tic_Tac_Toe();
            break;
        case 4:
            play_WORD_Tic_Tac_Toe();
            break;
        case 5:
            play_Misere_Tic_Tac_Toe();
            break;
        case 6:
            play_Diamond_Tic_Tac_Toe();
            break;
        case 7:
            play_four_by_four_Tic_Tac_toe();
            break;
        case 8:
            play_Pyramid_Tic_Tac_Toe();
            break;
        case 9:
            play_Numerical_Tic_Tac_Toe();
            break;
        case 10:
            play_Infinity_Tic_Tac_Toe();
            break;
        case 11:
            play_Memory_Tic_Tac_Toe();
            break;
        default:
            cout << "Invalid choice. Try again.\n";
            break;
        }
    }
}
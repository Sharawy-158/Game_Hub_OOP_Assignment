#include "Connect Four TicTacToe.h"

ConnectFourTicTacToeBoard::ConnectFourTicTacToeBoard() :bgf::Board <char>(6, 7, BLANK) {};

bool ConnectFourTicTacToeBoard::update_board(const bgf::Move<char>& move)
{
	int x = move.get_x();
	int y = move.get_y();

	char symbol = move.get_symbol();
	
	if (!in_bounds(x, y) || board[x][y] != BLANK)
	{
		return false;
	}

	
	if (x != rows - 1 && board[x + 1][y] == BLANK)
	{
		return false;
	}

	board[x][y] = symbol;
	n_moves++;
	return true;
}

bool ConnectFourTicTacToeBoard::is_win(const bgf::Player<char>& player) const
{
	char symbol = player.get_symbol();

	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j <= columns - 4; j++)
		{
			if (board[i][j] == symbol && board[i][j + 1] == symbol && board[i][j + 2] == symbol && board[i][j + 3] == symbol)
			{
				return true;
			}
		}
	}

	for (int i = 0; i <= rows-4; i++)
	{
		for (int j = 0; j < columns; j++)
	
		{
			if (board[i][j] == symbol && board[i + 1][j] == symbol && board[i + 2][j] == symbol && board[i + 3][j] == symbol)
			{
				return true;
			}
		}
	}

	for (int i = 0; i <= rows - 4; i++)
	{
		for (int j = 0; j <= columns - 4; j++)
		{
			if (board[i][j] == symbol && board[i + 1][j + 1] == symbol && board[i + 2][j + 2] == symbol && board[i + 3][j + 3] == symbol)
			{
				return true;
			}
		}
	}

	for (int i = 3; i >= 0; i--)
	{
		for (int j = 0; j <= columns - 4; j++)
		{

			if (board[i][j] == symbol && board[i - 1][j + 1] == symbol && board[i - 2][j + 2] == symbol && board[i - 3][j + 3] == symbol)
			{
				return true;
			}
		}
	}
	return false;
}

bool ConnectFourTicTacToeBoard::is_draw(const bgf::Player<char>& player) const
{
	return (n_moves == 42 && !is_win(player));
}

vector<bgf::Move<char>> ConnectFourTicTacToeBoard::get_valid_moves(char symbol) const
{
	vector<bgf::Move<char>> moves;

	for (int i = 0; i < columns; i++)
	{
		for (int j = rows - 1; j >= 0; j--)
		{
			if (board[j][i] == BLANK)
			{
				moves.push_back(bgf::Move<char>(j, i, symbol));
				break;
			}
		}
	}
	return  moves;
}

ConnectFourTicTacToeUI::ConnectFourTicTacToeUI() :bgf::ConsoleUI<char>(7){};

array<shared_ptr<bgf::Player<char>>, 2>ConnectFourTicTacToeUI::setup_players()
{
	array<shared_ptr<bgf::Player<char>>, 2> players;

	string name_1 = prompt_player_name("[X] Player");
	bgf::PlayerType type_1 = prompt_player_type("[X] Player");
	while (type_1 == bgf::PlayerType::AI)
	{
		cout << "Please choose between 1 and 2 because there is no Smart AI feature!!\n";
		type_1 = prompt_player_type("[X] Player");
	}
	if (type_1 == bgf::PlayerType::HUMAN)
	{
		players[0] = make_shared<bgf::Player<char>>(name_1, 'X', bgf::PlayerType::HUMAN);
	}
	else
	{
		players[0] = make_shared<bgf::RandomPlayer<char>>(name_1, 'X');
	}


	string name_2 = prompt_player_name("[O] Player");
	bgf::PlayerType type_2 = prompt_player_type("[O] Player");
	while (type_2 == bgf::PlayerType::AI)
	{
		cout << "Please choose between 1 and 2 because there is no Smart AI feature!!\n";
		type_2 = prompt_player_type("[O] Player");
	}
	if (type_2 == bgf::PlayerType::HUMAN)
	{
		players[1] = make_shared<bgf::Player<char>>(name_2, 'O', bgf::PlayerType::HUMAN);
	}
	else
	{
		players[1] = make_shared<bgf::RandomPlayer<char>>(name_2, 'O');
	}
	return players;
}

optional<bgf::Move<char>> ConnectFourTicTacToeUI::get_human_move(const bgf::Player<char>& player)
{
	int row, col;
	char symbol = player.get_symbol();

	cout << "\n" << player.get_name() << ", enter row and column : ";
	cout << endl;

	while (!(cin >> row >> col) || row < 0 || row > 5 || col < 0 || col > 6)
	{
		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		cout << "Invalid. Enter row (0-5), column (0-6) : ";
	}

	return bgf::Move<char>(row, col, symbol);
}
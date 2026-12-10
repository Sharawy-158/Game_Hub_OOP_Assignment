#include "SUS TicTacToe.h"

SUSTicTacToeBoard::SUSTicTacToeBoard() :bgf::Board <char> (3, 3, BLANK) {};

int SUSTicTacToeBoard::calc_points(const vector<vector<char>>& b)
{
	int count = 0;
	for (int i = 0; i < 3; i++)
	{
		if ((b[i][0] == 'S' && b[i][1] == 'U' && b[i][2] == 'S')
			||
			(b[0][i] == 'S' && b[1][i] == 'U' && b[2][i] == 'S'))
		{
			count++;
		}
	}

	if ((b[0][0] == 'S' && b[1][1] == 'U' && b[2][2] == 'S')
		||
		(b[0][2] == 'S' && b[1][1] == 'U' && b[2][0] == 'S'))
	{
		count++;
	}
	return count;
}

bool SUSTicTacToeBoard::update_board(const bgf::Move<char>& move)
{
	int x = move.get_x();
	int y = move.get_y();
	char s = move.get_symbol(); 

	if (!in_bounds(x, y) || board[x][y] != BLANK)
	{
		return false;
	}

	int before = calc_points(board);
	n_moves++;
	board[x][y] = s;
	int gained = calc_points(board) - before;

	if (s == 'S')
	{
		SUSTicTacToeBoard::score_s += gained;
	}
	else
	{
		SUSTicTacToeBoard::score_u += gained;
	}
	return true;
}

bool SUSTicTacToeBoard::is_win(const bgf::Player<char>& player) const
{

	if (n_moves < 9) return false;
	if (player.get_symbol() == 'S') return score_s > score_u;
	return score_u > score_s;
}

bool SUSTicTacToeBoard::is_lose(const bgf::Player<char>& player) const
{

	if (n_moves < 9) return false;
	if (player.get_symbol() == 'S') return score_s < score_u;
	return score_u < score_s;
}

bool SUSTicTacToeBoard::is_draw(const bgf::Player<char>& player) const
{
	return n_moves == 9 && score_s == score_u;
}

vector<bgf::Move<char>> SUSTicTacToeBoard::get_valid_moves(char symbol) const
{
	vector<bgf::Move<char>> moves;

	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < columns; j++)
		{
			if (board[i][j] == BLANK)
			{
				moves.push_back(bgf::Move<char>(i, j, symbol));
			}
		}
	}
	return moves;
}

SUSTicTacToeUI::SUSTicTacToeUI() :bgf::ConsoleUI<char>(3) {};

array<shared_ptr<bgf::Player<char>>, 2> SUSTicTacToeUI::setup_players()
{
	array<shared_ptr<bgf::Player<char>>, 2> players;

	string name_1 = prompt_player_name("[S] Player");
	bgf::PlayerType type_1 = prompt_player_type("[S] Player");
	while (type_1 == bgf::PlayerType::AI)
	{
		cout << "Please choose between 1 and 2 because there is no Smart AI feature!!\n";
		type_1 = prompt_player_type("[S] Player");
	}
	if (type_1 == bgf::PlayerType::HUMAN)
	{
		players[0] = make_shared<bgf::Player<char>>(name_1, 'S', bgf::PlayerType::HUMAN);
	}
	else
	{
		players[0] = make_shared<bgf::RandomPlayer<char>>(name_1, 'S');
	}


	string name_2 = prompt_player_name("[U] Player");
	bgf::PlayerType type_2 = prompt_player_type("[U] Player");
	while (type_2 == bgf::PlayerType::AI)
	{
		cout << "Please choose between 1 and 2 because there is no Smart AI feature!!\n";
		type_2 = prompt_player_type("[U] Player");
	}
	if (type_2 == bgf::PlayerType::HUMAN)
	{
		players[1] = make_shared<bgf::Player<char>>(name_2, 'U', bgf::PlayerType::HUMAN);
	}
	else
	{
		players[1] = make_shared<bgf::RandomPlayer<char>>(name_2, 'U');
	}
	return players;
}

optional<bgf::Move<char>> SUSTicTacToeUI::get_human_move(const bgf::Player<char>& player)
{
	string name = player.get_name();

	int row, col;
	char symbol = player.get_symbol();

	if (symbol == 'S')
	{
		cout << "\n" << player.get_name() << ", enter row and column : ";
		cout << endl;
	}
	else
	{
		cout << "\n" << player.get_name() << ", enter row and column : ";
		cout << endl;
	}

	while (!(cin >> row >> col) || row < 0 || row > 2 || col < 0 || col > 2)
	{
		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		cout << "Invalid. Enter row (0-2), column (0-2) : ";
	}
	return bgf::Move<char>(row, col, symbol);
}



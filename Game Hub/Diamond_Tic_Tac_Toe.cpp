#include "Diamond_Tic_Tac_Toe.h"
#include"BoardGame_Framework.h"

using namespace std;
using namespace bgf;

Diamond_Tic_Tac_Toe_Board::Diamond_Tic_Tac_Toe_Board() :Board<char>(7, 7, BLANK) {}

bool Diamond_Tic_Tac_Toe_Board::update_board(const Move<char>& move)
{
	int x = move.get_x();
	int y = move.get_y();
	char s = move.get_symbol();
	int c = columns / 2;

	if (!in_bounds(x, y) || abs(x - c) + abs(y - c) > c || board[x][y] != BLANK)
		return false;

	board[x][y] = s;
	++n_moves;
	return true;
}

bool Diamond_Tic_Tac_Toe_Board::is_win(const Player<char>& player)const
{
	char s = player.get_symbol();
	int longest_row = 0;
	int longest_col = 0;
	int longest_d1 = 0;
	int longest_d2 = 0;

	for (int i = 0; i < rows; i++)
	{
		int count = 0;
		for (int j = 0; j < columns; j++)
		{
			if (board[i][j] == s)
				count++;
			else
				count = 0;

			longest_row = max(longest_row, count);
		}
	}

	for (int j = 0; j < columns; j++)
	{
		int count = 0;
		for (int i = 0; i < rows; i++)
		{
			if (board[i][j] == s)
				count++;
			else
				count = 0;

			longest_col = max(longest_col, count);
		}
	}

	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < columns; j++)
		{
			if (i != 0 && j != 0) continue;

			int count = 0;
			int x = i, y = j;
			while (in_bounds(x, y))
			{
				if (board[x][y] == s)
					count++;
				else
					count = 0;

				longest_d1 = max(longest_d1, count);
				x++;
				y++;
			}
		}
	}

	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < columns; j++)
		{
			if (i != 0 && j != columns - 1) continue;

			int count = 0;
			int x = i, y = j;
			while (in_bounds(x, y))
			{
				if (board[x][y] == s)
					count++;
				else
					count = 0;

				longest_d2 = max(longest_d2, count);
				x++;
				y--;
			}
		}
	}

	int longest[4] = { longest_row, longest_col, longest_d1, longest_d2 };

	for (int a = 0; a < 4; a++)
		for (int b = 0; b < 4; b++)
			if (a != b && longest[a] >= 3 && longest[b] >= 4)
				return true;

	return false;

}

bool Diamond_Tic_Tac_Toe_Board::is_draw(const Player<char>& player)const
{
	return n_moves == 25 && !is_win(player);
}

vector<Move<char>>Diamond_Tic_Tac_Toe_Board::get_valid_moves(char symbol)const
{
	vector < Move<char>>moves;
	int c = columns / 2;

	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < columns; j++)
		{
			if (board[i][j] == BLANK && abs(i - c) + abs(j - c) <= c)
			{
				moves.push_back(Move<char>(i, j, symbol));
			}
		}
	}

	return moves;
}

array<shared_ptr<Player<char>>, 2>Diamond_Tic_Tac_Toe_UI::setup_players()
{
	array<shared_ptr<Player<char>>, 2>players;
	char symbols[2] = { 'X','O' };

	for (int i = 0; i < 2; i++)
	{
		string name = prompt_player_name("player");
		PlayerType type = prompt_player_type("Player");

		if (type == PlayerType::HUMAN)
			players[i] = make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);

		else
			players[i] = make_shared<RandomPlayer<char>>(name, symbols[i]);
	}
	return players;
}

optional<Move<char>>Diamond_Tic_Tac_Toe_UI::get_human_move(const Player<char>& player)
{
	int x, y;
	cout << player.get_name() << ", enter row and column: ";
	cin >> x >> y;
	return Move<char>(x, y, player.get_symbol());
}

vector<vector<char>> Diamond_Tic_Tac_Toe_Board::get_display_matrix() const
{
	auto m = board;
	int c = columns / 2;
	for (int i = 0; i < rows; i++)
		for (int j = 0; j < columns; j++)
			if (abs(i - c) + abs(j - c) > c)
				m[i][j] = '#';
	return m;
}

void Diamond_Tic_Tac_Toe_UI::display_board_matrix(const vector<vector<char>>& matrix) const
{
	int rows = matrix.size();
	int cols = matrix[0].size();
	int c = cols / 2;

	cout << "\n    ";
	for (int j = 0; j < cols; j++)
		cout << " " << j << "  ";
	cout << "\n";

	for (int i = 0; i < rows; i++)
	{
		cout << " " << i << "  "; 

		for (int j = 0; j < cols; j++)
		{
			if (abs(i - c) + abs(j - c) <= c)
				cout << "[" << matrix[i][j] << "] ";
			else
				cout << "    ";
		}
		cout << "\n\n";
	}
}


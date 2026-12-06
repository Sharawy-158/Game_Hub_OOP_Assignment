#include "NumericalTicTacToe.h"

NumericalTicTacToeBoard::NumericalTicTacToeBoard(): bgf::Board<int>(3, 3, BLANK) {}

bool NumericalTicTacToeBoard::update_board(const bgf::Move<int>& move)
{
	int x = move.get_x();
	int y = move.get_y();
	int n = move.get_symbol();

	if (n < 1 || n > 9 || used.count(n))
	{
		return false;
	}

	if (!in_bounds(x, y) || board[x][y] != 0)
	{
		return false;
	}

	n_moves++;
	board[x][y] = move.get_symbol();
	used.insert(move.get_symbol());
	return true;
}

bool check_cell(int a, int b, int c)
{
	return a != 0 && b != 0 && c != 0 && a + b + c == 15;
}

bool NumericalTicTacToeBoard::is_win(const bgf::Player<int>& player) const
{
	int num = player.get_symbol();

	for (int i = 0; i < 3; i++)
	{
		if ((check_cell(board[i][0], board[i][1], board[i][2]))
			||
			(check_cell(board[0][i], board[1][i], board[2][i])))
		{
			return true;
		}
	}
	return (check_cell(board[0][0], board[1][1], board[2][2]))
		   ||
		   (check_cell(board[0][2], board[1][1], board[2][0]));
}

bool NumericalTicTacToeBoard::is_draw(const bgf::Player<int>& player) const
{
	return (n_moves == 9 && !is_win(player));
}

vector<bgf::Move<int>> NumericalTicTacToeBoard::get_valid_moves(int symbol) const
{
	vector <bgf::Move<int>> moves;
	int first = (symbol == 1) ? 1 : 2;

	for (int n = first; n <= 9; n += 2)
	{
		if (used.count(n))
		{
			continue;
		}
		for (int i = 0; i < rows; i++)
		{
			for (int j = 0; j < columns; j++)
			{
				if (board[i][j] == BLANK)
				{
					moves.push_back(bgf::Move<int>(i, j, n));
				}
			}
		}
	}
	return moves;
}

NumericalTicTacToeUI::NumericalTicTacToeUI() :bgf::ConsoleUI<int>(3)
{
	for (int i = 0; i <= 9; ++i)
	{
		numbers.push_back(1);
	}
	numbers[0] = 0;
};

array<shared_ptr<bgf::Player<int>>, 2> NumericalTicTacToeUI::setup_players()
{
	array<shared_ptr<bgf::Player<int>>, 2> players;

	string player_name_1 = prompt_player_name("Player 1 (ODD)");
	bgf::PlayerType player_type_1 = prompt_player_type("Player Type 1 (ODD)");

	while (player_type_1 == bgf::PlayerType::AI)
	{
		cout << "Please choose between 1 and 2 because there is no Smart AI feature!!\n";
		player_type_1 = prompt_player_type("Player Type");
	}

	switch (player_type_1)
	{
	case bgf::PlayerType::HUMAN:
		players[0] = make_shared<bgf::Player<int>>(player_name_1, 1, player_type_1);
		break;
	case bgf::PlayerType::RANDOM:
		players[0] = make_shared<bgf::RandomPlayer<int>>(player_name_1, 1);
		break;
	}


	string player_name_2 = prompt_player_name("Player 2 (EVEN)");
	bgf::PlayerType player_type_2 = prompt_player_type("Player Type 2 (EVEN)");

	while (player_type_2 == bgf::PlayerType::AI)
	{
		cout << "Please choose between 1 and 2 because there is no Smart AI feature!!\n";
		player_type_2 = prompt_player_type("Player Type");
	}

	switch (player_type_2)
	{
	case bgf::PlayerType::HUMAN:
		players[1] = make_shared<bgf::Player<int>>(player_name_2, 2, player_type_2);
		break;
	case bgf::PlayerType::RANDOM:
		players[1] = make_shared<bgf::RandomPlayer<int>>(player_name_2, 2);
		break;
	}

	return players;
}

void print_available_num(vector<int> nums, char num)
{
	for (int i = 0; i < nums.size(); i++)
	{
		if (num == 'e' && nums[i] > 0 && i % 2 == 0)
		{
			cout << i << " ";
		}
		else if (num == 'o' && nums[i] > 0 && i % 2 != 0)
		{
			cout << i << " ";
		}
	}
}
		
optional<bgf::Move<int>> NumericalTicTacToeUI::get_human_move(const bgf::Player<int>& player)
{
	int num = player.get_symbol();
	int row, col, val;

	

	if (num % 2 != 0)
	{
		cout << "\n" << player.get_name() << ", enter row, column, odd number : ";
		print_available_num(numbers, 'o');
		cout << endl;
	}
	else
	{
		cout << "\n" << player.get_name() << ", enter row, column, even number : ";
		print_available_num(numbers, 'e');
		cout << endl;
	}


	while (!(std::cin >> row >> col >> val) || row < 0 || row > 2 || col < 0 || col > 2
		|| val < 1 || val > 9 || (val % 2 != num % 2))
	{
		cin.clear();
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		cout << "Invalid. Enter row (0-2), column (0-2) and one of YOUR numbers: ";
	}
	numbers[val] = 0;
	return bgf::Move<int>(row, col, val);
}
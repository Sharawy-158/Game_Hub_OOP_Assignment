#include "four_by_four_Tic_Tac_Toe.h"
#include "BoardGame_Framework.h"

using namespace std;
using namespace bgf;

Four_By_Four_Board::Four_By_Four_Board() : Board<char>(4, 4, BLANK)
{
	board[0][0] = 'O'; board[0][1] = 'X'; board[0][2] = 'O'; board[0][3] = 'X';
	board[3][0] = 'X'; board[3][1] = 'O'; board[3][2] = 'X'; board[3][3] = 'O';
}

bool Four_By_Four_Board::update_board(const Move<char>& move)
{
	if (!move.has_origin())
		return false;

	int x = move.get_x();
	int y = move.get_y();
	int fx = move.get_from_x().value();
	int fy = move.get_from_y().value();
	char s = move.get_symbol();

	if (!in_bounds(x, y) || !in_bounds(fx, fy))
		return false;

	if (board[fx][fy] != s)        
		return false;

	if (board[x][y] != BLANK)      
		return false;

	if (abs(x - fx) + abs(y - fy) != 1) 
		return false;

	board[fx][fy] = BLANK;
	board[x][y] = s;
	++n_moves;
	return true;
}

bool Four_By_Four_Board::is_win(const Player<char>& player) const
{
	char s = player.get_symbol();


	for (int i = 0; i < 4; i++)
		for (int j = 0; j <= 1; j++)
			if (board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s)
				return true;


	for (int j = 0; j < 4; j++)
		for (int i = 0; i <= 1; i++)
			if (board[i][j] == s && board[i + 1][j] == s && board[i + 2][j] == s)
				return true;


	for (int i = 0; i <= 1; i++)
		for (int j = 0; j <= 1; j++)
			if (board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s)
				return true;


	for (int i = 0; i <= 1; i++)
		for (int j = 2; j <= 3; j++)
			if (board[i][j] == s && board[i + 1][j - 1] == s && board[i + 2][j - 2] == s)
				return true;

	return false;
}

bool Four_By_Four_Board::is_draw(const Player<char>& player) const
{
	if (is_win(player))
		return false;

	char opponent = (player.get_symbol() == 'X') ? 'O' : 'X';

	return get_valid_moves(opponent).empty() || n_moves >= 100;
}
vector<Move<char>> Four_By_Four_Board::get_valid_moves(char symbol) const
{
	vector<Move<char>> moves;

	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < columns; j++)
		{
			if (board[i][j] != symbol) continue;

			
			for (int d = 0; d < 4; d++)
			{
				int nx = i + (d == 0 ? -1 : d == 1 ? 1 : 0);
				int ny = j + (d == 2 ? -1 : d == 3 ? 1 : 0);

				if (in_bounds(nx, ny) && board[nx][ny] == BLANK)
					moves.push_back(Move<char>(nx, ny, symbol, i, j));
			}
		}
	}
	return moves;
}

array<shared_ptr<Player<char>>, 2> Four_By_Four_UI::setup_players()
{
	array<shared_ptr<Player<char>>, 2> players;
	char symbols[2] = { 'X', 'O' };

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

optional<Move<char>> Four_By_Four_UI::get_human_move(const Player<char>& player)
{
	int fx, fy, x, y;
	cout << player.get_name() << ", enter token row and column, then new row and column: ";

	if (!(cin >> fx >> fy >> x >> y))
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		return nullopt;
	}
	return Move<char>(x, y, player.get_symbol(), fx, fy);
}
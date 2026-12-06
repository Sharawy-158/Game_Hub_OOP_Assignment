#include "Memory_Tic_Tac_Toe.h"
#include"BoardGame_Framework.h"

using namespace bgf;
using namespace std;

Memory_Tic_Tac_Toe_Board::Memory_Tic_Tac_Toe_Board() :Board<char>(3, 3, BLANK) {}

bool Memory_Tic_Tac_Toe_Board::update_board(const Move<char>& move)
{
	int x, y;
	char s = move.get_symbol();
	x = move.get_x();
	y = move.get_y();

	if (!in_bounds(x, y) || board[x][y] != BLANK)
		return false;

	board[x][y] = s;
	++n_moves;
	return true;
}

bool Memory_Tic_Tac_Toe_Board::is_win(const Player<char>& player)const
{
	char s = player.get_symbol();
	for (int i = 0; i < 3; i++)
	{
		if ((board[i][0] == s && board[i][1] == s && board[i][2] == s)
			|| board[0][i] == s && board[1][i] == s && board[2][i] == s)
			return true;
	}
	return (board[0][0] == s && board[1][1] == s && board[2][2] == s)
		|| (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool Memory_Tic_Tac_Toe_Board::is_draw(const Player<char>& player)const
{
	return n_moves == 9 && !is_win(player);
}

vector<Move<char>>Memory_Tic_Tac_Toe_Board::get_valid_moves(char symbol)const
{
	vector < Move<char>>moves;
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < columns; j++)
		{
			if (board[i][j] == BLANK)
			{
				moves.push_back(Move<char>(i, j, symbol));
			}
		}
	}
	return moves;
}

array<shared_ptr<Player<char>>, 2>Memory_Tic_Tac_Toe_UI::setup_players()
{
	array<shared_ptr<Player<char>>, 2>players;
	char symbols[2] = { 'X','O' };

	for (int i = 0; i < 2; i++)
	{
		string name = prompt_player_name("player");
		PlayerType type = prompt_player_type("Player");

		switch (type)
		{
		case PlayerType::RANDOM:
			players[i] = make_shared<RandomPlayer<char>>(name, symbols[i]);
			break;
		case PlayerType::AI:
			players[i] = make_shared<Memory_Minimax_Player>(name, symbols[i]);
			break;
		default:
			players[i] = make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
			break;
		}
	}
	return players;
}

optional<Move<char>>Memory_Tic_Tac_Toe_UI::get_human_move(const Player<char>& player)
{
	int x, y;
	cout << player.get_name() << ", enter row and column: ";
	cin >> x >> y;
	return Move<char>(x, y, player.get_symbol());
}

vector<vector<char>>Memory_Tic_Tac_Toe_Board::get_display_matrix()const
{
	vector<vector<char>> DisplayBoard(rows, vector<char>(columns, BLANK));

	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < columns; j++)
		{
			if (board[i][j] != BLANK)
				DisplayBoard[i][j] = '?';
		}
	}
	return DisplayBoard;
}

bool Memory_Tic_Tac_Toe_Board::undo_move(const Move<char>& move)
{
	int x = move.get_x();
	int y = move.get_y();

	if (!in_bounds(x, y) || board[x][y] == BLANK)
		return false;

	board[x][y] = BLANK;
	--n_moves;
	return true;
}

unique_ptr<Board<char>> Memory_Tic_Tac_Toe_Board::clone() const
{
	return make_unique<Memory_Tic_Tac_Toe_Board>(*this);
}

Memory_Minimax_Player::Memory_Minimax_Player(string name, char symbol) :Player<char>(name, symbol, PlayerType::AI) {}

char Memory_Minimax_Player::opponent_symbol() const
{
	return (symbol == 'X') ? 'O' : 'X';
}

int Memory_Minimax_Player::minimax(Board<char>& sim_board, int depth, bool is_maximizing) const
{
	Player<char> self_probe(name, symbol, PlayerType::AI);
	Player<char> opp_probe("Opponent", opponent_symbol(), PlayerType::HUMAN);

	if (sim_board.is_win(self_probe)) return 10 - depth;
	if (sim_board.is_win(opp_probe))  return depth - 10;
	if (sim_board.is_draw(self_probe)) return 0;

	if (is_maximizing)
	{
		int best = numeric_limits<int>::min();
		for (const auto& m : sim_board.get_valid_moves(symbol))
		{
			sim_board.update_board(m);
			best = max(best, minimax(sim_board, depth + 1, false));
			sim_board.undo_move(m);
		}
		return best;
	}
	else
	{
		int best = numeric_limits<int>::max();
		for (const auto& m : sim_board.get_valid_moves(opponent_symbol()))
		{
			sim_board.update_board(m);
			best = min(best, minimax(sim_board, depth + 1, true));
			sim_board.undo_move(m);
		}
		return best;
	}
}

optional<Move<char>> Memory_Minimax_Player::choose_move()
{
	const Board<char>* real_board = get_board_ptr();
	if (!real_board) return nullopt;

	unique_ptr<Board<char>> sim_board = real_board->clone();
	if (!sim_board) return nullopt;

	auto candidates = sim_board->get_valid_moves(symbol);
	if (candidates.empty()) return nullopt;

	int best_score = numeric_limits<int>::min();
	optional<Move<char>> best_move = nullopt;

	for (const auto& m : candidates)
	{
		sim_board->update_board(m);
		int score = minimax(*sim_board, 0, false);
		sim_board->undo_move(m);

		if (score > best_score)
		{
			best_score = score;
			best_move = m;
		}
	}
	return best_move;
}
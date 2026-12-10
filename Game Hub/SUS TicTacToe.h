#pragma once
#include "BoardGame_Framework.h"
using namespace std;

class SUSTicTacToeBoard :public bgf::Board<char>
{
private:
	static constexpr char BLANK = ' ';
	
public:
	int score_s = 0;
	int score_u = 0;

	SUSTicTacToeBoard();
	virtual bool update_board(const bgf::Move<char>& move);
	virtual bool is_win(const bgf::Player<char>& player) const;
	virtual bool is_lose(const bgf::Player<char>& player) const;
	virtual bool is_draw(const bgf::Player<char>& player) const;

	virtual vector<bgf::Move<char>> get_valid_moves(char symbol) const;

	int calc_points(const vector<vector<char>>& b);

};

class SUSTicTacToeUI :public bgf::ConsoleUI<char>
{
public:

	SUSTicTacToeUI();

	virtual array<std::shared_ptr<bgf::Player<char>>, 2> setup_players();
	virtual optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player);
};
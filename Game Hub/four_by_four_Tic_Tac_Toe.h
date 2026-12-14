#pragma once
#include "BoardGame_Framework.h"
#include <vector>
#include <memory>
#include <algorithm>
#include <limits>
#include <cstdlib>

using namespace bgf;
using namespace std;

class Four_By_Four_Board : public Board<char>
{
private:
	static constexpr char BLANK = '-';
public:
	Four_By_Four_Board();

	bool update_board(const Move<char>& move) override;
	bool is_win(const Player<char>& player) const override;
	bool is_draw(const Player<char>& player) const override;
	vector<Move<char>> get_valid_moves(char symbol) const override;
};

class Four_By_Four_UI : public ConsoleUI<char>
{
public:
	array<shared_ptr<Player<char>>, 2> setup_players() override;
	optional<Move<char>> get_human_move(const Player<char>& player) override;
};
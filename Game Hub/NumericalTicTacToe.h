#pragma once
#include "BoardGame_Framework.h"
#include <set>
using namespace std;

class NumericalTicTacToeBoard : public bgf::Board <int>
{
private:
	static constexpr int BLANK = 0;
	set<int>used;
public :

	NumericalTicTacToeBoard();

	virtual bool update_board(const bgf::Move<int>& move) override;
	virtual bool is_win(const bgf::Player<int>& player)const override;
	virtual bool is_draw(const bgf::Player<int>& player) const override;

	vector<bgf::Move<int>> get_valid_moves(int symbol) const override;

	

};


class NumericalTicTacToeUI :public bgf::ConsoleUI<int>
{
public:
	vector<int>numbers;
	NumericalTicTacToeUI();


	virtual std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players();
	virtual std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player);
};
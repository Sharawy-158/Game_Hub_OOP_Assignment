#pragma once
#include"BoardGame_Framework.h"
#include<vector>
#include<memory>
#include<algorithm>
#include<limits>

using namespace bgf;
using namespace std;

class Diamond_Tic_Tac_Toe_Board :public Board<char>
{
private:
	static constexpr char BLANK = ' ';

public:
	Diamond_Tic_Tac_Toe_Board();

	bool update_board(const Move<char>& move)override;

	bool is_win(const Player<char>& player)const override;

	bool is_draw(const Player<char>& player)const override;

	vector<Move<char>>get_valid_moves(char symbol)const override;

	vector<vector<char>> get_display_matrix() const override;

};

class Diamond_Tic_Tac_Toe_UI :public ConsoleUI<char>
{
public:
	array<shared_ptr<Player<char>>, 2>setup_players() override;

	optional<Move<char>>get_human_move(const Player<char>& player)override;

	void display_board_matrix(const vector<vector<char>>& matrix) const override;

};


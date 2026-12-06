#pragma once
#include"BoardGame_Framework.h"
#include<vector>
#include<memory>
#include<algorithm>
#include<limits>

using namespace bgf;
using namespace std;

class Memory_Tic_Tac_Toe_Board :public Board<char>
{
private:
	static constexpr char BLANK = ' ';

public:
	Memory_Tic_Tac_Toe_Board();

	bool update_board(const Move<char>& move)override;

	bool is_win(const Player<char>& player)const override;

	bool is_draw(const Player<char>& player)const override;

	vector<Move<char>>get_valid_moves(char symbol)const override;

	vector<vector<char>>get_display_matrix()const;

	bool undo_move(const Move<char>& move) override;

	unique_ptr<Board<char>> clone() const override;
};

class Memory_Minimax_Player : public Player<char>
{
private:
	char opponent_symbol() const;
	int minimax(Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
	Memory_Minimax_Player(string name, char symbol);
	optional<Move<char>> choose_move() override;
};

class Memory_Tic_Tac_Toe_UI :public ConsoleUI<char>
{
public:
	array<shared_ptr<Player<char>>, 2>setup_players() override;

	optional<Move<char>>get_human_move(const Player<char>& player)override;


};
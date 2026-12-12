#pragma once
#include "BoardGame_Framework.h" 
#include<algorithm>
using namespace std;
using  namespace bgf;

class PyramidXO_Board :public Board<char> {
private:
    static constexpr char BLANK = ' ';
   
public:
    PyramidXO_Board();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;

    bool Is_inbounds(int r, int c) const;
    
    vector<Move<char>> get_valid_moves(char symbol) const override;
};


class PyramidXO_ConsoleUI : public ConsoleUI<char> {
public:
    PyramidXO_ConsoleUI();

    array<shared_ptr<Player<char>>, 2>setup_players() override;

    void display_board_matrix(const vector<vector<char>>& matrix) const override;

    optional<Move<char>>get_human_move(const Player<char>& player)override;
};
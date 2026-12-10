#pragma once
#include "BoardGame_Framework.h"
#include <algorithm>
using namespace std;
using namespace bgf;


class FiveBYFiveXO_Board : public Board<char> {
private:
    static constexpr char BLANK = ' ';
   

public:
    FiveBYFiveXO_Board();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;

    int IS_Sequence(const int& row, const int& col, const char& s)const ;
    int count_sequences(char s) const;

    vector<Move<char>> get_valid_moves(char symbol) const override;

};


class FiveBYFiveXO_ConsoleUI : public ConsoleUI<char> {
public:
    FiveBYFiveXO_ConsoleUI();

    array<shared_ptr<Player<char>>, 2>setup_players() override;

    optional<Move<char>>get_human_move(const Player<char>& player)override;
};
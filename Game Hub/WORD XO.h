#pragma once
#include "BoardGame_Framework.h"
#include <fstream>
#include <algorithm>

using namespace std;
using namespace bgf;


class WordXO_Board: public Board<char> {
private:
    static constexpr char BLANK = ' ';
    vector<string>filewords;

public:
    WordXO_Board();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;

    vector<Move<char>> get_valid_moves(char symbol) const override;

    bool Is_3Word_Exist(char s1, char s2, char s3) const;


};


class WordXO_ConsoleUI : public ConsoleUI<char> {
public:
    WordXO_ConsoleUI();

    array<shared_ptr<Player<char>>, 2>setup_players() override;

    optional<Move<char>>get_human_move(const Player<char>& player)override;

};
#pragma once
#include "BoardGame_Framework.h" 
#include <queue>
#include<algorithm>

using namespace std;
using  namespace bgf;

class InifinteXO_Board :public Board<char> {

private:
    static constexpr char BLANK = ' ';
    queue<pair<int, int>>Oldest_PlayerX;
    queue<pair<int, int>>Oldest_PlayerO;

public:
    InifinteXO_Board();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;

    vector<Move<char>> get_valid_moves(char symbol) const override;

};


class InifinteXO_ConsoleUI : public ConsoleUI<char> {
public:
    InifinteXO_ConsoleUI();

    array<shared_ptr<Player<char>>, 2>setup_players() override;

    optional<Move<char>>get_human_move(const Player<char>& player)override;

};
#include "5 by 5 XO.h"


// ==================== XOBoard ====================

FiveBYFiveXO_Board::FiveBYFiveXO_Board()
    : Board<char>(5, 5, BLANK) {  
}


bool FiveBYFiveXO_Board::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;

    ++n_moves;
    return true;
}



int FiveBYFiveXO_Board::IS_Sequence(const int &row, const int &col , const char &s)const {
    int count = 0;

    if (in_bounds(row, col + 1) && in_bounds(row,  col + 2) ) {
        if (board[row][col + 1] == s && board[row][col + 2] == s) 
            count++;
                
    }

    if (in_bounds(row + 1, col ) && in_bounds(row + 2,col)) {
        if (board[row + 1][col ] == s && board[row + 2][col ] == s) 
            count++;
             
    }

    if (in_bounds(row + 1, col + 1) && in_bounds(row + 2,col+2) ) {
        if (board[row + 1][col + 1]==s && board[row+2][col+2]==s ) 
            count++;
                
    }

    if (in_bounds(row + 1, col - 1) && in_bounds(row + 2, col - 2) ) {
        if (board[row + 1][col - 1] == s && board[row + 2][col - 2] == s ) 
            count++;
                
    }

    return count;
}

int FiveBYFiveXO_Board::count_sequences(char s) const {
    int total = 0;
    for (int i = 0; i < 5; ++i)
        for (int j = 0; j < 5; ++j)
            if (board[i][j] == s)
                total += IS_Sequence(i, j, s);
    return total;
}

bool FiveBYFiveXO_Board::is_win(const Player<char>& player) const {
   
    char s = player.get_symbol();
    char other;
    if (s == 'X') other = 'O';
    else other = 'X';
  
    int MEcount = count_sequences(s);
    int Othercount = count_sequences(other);
    return n_moves == 24 && (MEcount > Othercount) ;
}

bool FiveBYFiveXO_Board::is_lose(const Player<char>& player) const {

    char s = player.get_symbol();
    char other;
    if (s == 'X') other = 'O';
    else other = 'X';

    int MEcount = count_sequences(s);
    int Othercount = count_sequences(other);
    return n_moves == 24 && (MEcount < Othercount);
}

bool FiveBYFiveXO_Board::is_draw(const Player<char>& player) const {
    return n_moves == 24 && ( count_sequences('X') == count_sequences('O') );
}




vector<Move<char>> FiveBYFiveXO_Board::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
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







// ==================== XOConsoleUI ====================

FiveBYFiveXO_ConsoleUI::FiveBYFiveXO_ConsoleUI()
    : ConsoleUI<char>(5) {
}


array<shared_ptr<Player<char>>, 2> FiveBYFiveXO_ConsoleUI::setup_players() {


    array<shared_ptr<Player<char>>, 2>players;

    string name1 = prompt_player_name("player X");
    PlayerType type1 = prompt_player_type("Player X");

    switch (type1)
    {
    case PlayerType::HUMAN:
        players[0] = make_shared<Player<char>>(name1, 'X', PlayerType::HUMAN);
        break;
    default:
        players[0] = make_shared<RandomPlayer<char>>(name1, 'X');
        break;
    }

    string name2 = prompt_player_name("player O");
    PlayerType type2 = prompt_player_type("Player O");

    switch (type2)
    {
    case PlayerType::HUMAN:
        players[1] = make_shared<Player<char>>(name2, 'O', PlayerType::HUMAN);
        break;
    default:
        players[1] = make_shared<RandomPlayer<char>>(name2, 'O');
        break;

    }
    return players;
}


optional<Move<char>> FiveBYFiveXO_ConsoleUI::get_human_move(const Player<char>& player) {

    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), Enter Valid Posistion in Grid (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return Move<char>(x, y, player.get_symbol());

}
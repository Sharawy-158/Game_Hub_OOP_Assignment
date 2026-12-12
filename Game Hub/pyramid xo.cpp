#include "pyramid xo.h"


// ==================== XOBoard ====================

PyramidXO_Board::PyramidXO_Board()
    : Board<char>(3, 5, BLANK) {
}


bool PyramidXO_Board::Is_inbounds(int r, int c) const {
    if (r < 0 || r > 2) return false;
    int start = 2 - r;
    int end = 2 + r;
    return c >= start && c <= end;
}

bool PyramidXO_Board::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!Is_inbounds(x, y) || board[x][y] != BLANK)  
        return false;
   
    board[x][y] = sym;

    ++n_moves;
    return true;
}

bool PyramidXO_Board::is_win(const Player<char>& player) const {
    char s = player.get_symbol();

        if (
              (board[0][2] == s && board[1][2] == s && board[2][2] == s)
              ||
              (board[0][2] == s && board[1][3] == s && board[2][4] == s) 
              ||
              (board[0][2] == s && board[1][1] == s && board[2][0] == s)
            ) 
            return true;
        
    

    return (board[1][1] == s && board[1][2] == s && board[1][3] == s)
           ||
           (board[2][0] == s && board[2][1] == s && board[2][2] == s)
           ||
           (board[2][1] == s && board[2][2] == s && board[2][3] == s)
           ||
           (board[2][2] == s && board[2][3] == s && board[2][4] == s);
}

bool PyramidXO_Board::is_draw(const Player<char>& player) const {
    return n_moves == 9 && !(is_win(player));
}

vector<Move<char>> PyramidXO_Board::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < columns; j++)
        {
            if (board[i][j] == BLANK && Is_inbounds(i , j))
            {
                moves.push_back(Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}



// ==================== XOConsoleUI ====================

PyramidXO_ConsoleUI::PyramidXO_ConsoleUI()
    : ConsoleUI<char>(3) {
}


array<shared_ptr<Player<char>>, 2> PyramidXO_ConsoleUI::setup_players() {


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


optional<Move<char>> PyramidXO_ConsoleUI::get_human_move(const Player<char>& player) {

    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), Enter Valid Posistion, Rows(0_2) and Cols(0_4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter Valid Posistion, Rows(0_2) and Cols(0_4): ";
    }

    return Move<char>(x, y, player.get_symbol());

}


void PyramidXO_ConsoleUI::display_board_matrix(const vector<vector<char>>& matrix) const  {
   
    if (matrix.empty() || matrix[0].empty()) return;

    cout << "\n\n" << setfill(' ') << setw(7) << 0 << setw(7) << 1 << setw(7) << 2 <<  setw(7) << 3 << setw(7) << 4<<  "\n";


    cout << setfill(' ') << setw(17) << "" << setfill('_') << setw(8) << "" << endl;     
    cout <<" " <<0 << setfill(' ') << setw(19) << " |   " << matrix[0][2] << "  | \n" ;
        

    cout << setfill(' ') << setw(10) << "" << setfill('_') << setw(22) << "" << endl;            
    cout << " " << 1 << setfill(' ') << setw(12) <<  " |   " << matrix[1][1] << "  |   "<<matrix[1][2]<<"  |   "<<matrix[1][3]<<"  |\n";
        
    cout << setfill(' ') << setw(3) << "" << setfill('_') << setw(36) << "" << endl;
    cout << " " << 2 << setfill(' ') << setw(1) << " |   " << matrix[2][0] << "  |   " << matrix[2][1] << "  |   " << matrix[2][2] << "  |   " << matrix[2][3] << "  |   " << matrix[2][4]<<"  |\n";


    cout << setfill(' ') << setw(3) << "" << setfill('_') << setw(36) << "" << "\n\n";
}
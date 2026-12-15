#include "infinite xo.h"
using  namespace std;
using  namespace bgf;

// ==================== Infinity_XO_Board ====================

InifinteXO_Board::InifinteXO_Board()
    : Board<char>(3, 3, BLANK) {
}

bool InifinteXO_Board::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    if (sym == 'O' || sym == 'o') 
        Oldest_PlayerO.push({ x, y });

    else if (sym == 'X' || sym == 'x') 
        Oldest_PlayerX.push({ x, y });

     board[x][y] = sym;

     if (sym == 'O' || sym == 'o') {

         if (Oldest_PlayerX.size() >= 3) {
             pair<int, int>temp = Oldest_PlayerX.front();
             int r = temp.first;
             int c = temp.second;
             board[r][c] = BLANK;
             Oldest_PlayerX.pop();
         }
     }

     else if (sym == 'X' || sym == 'x') {
         if (Oldest_PlayerO.size() >= 3) {

             pair<int, int>temp = Oldest_PlayerO.front();
             int  r = temp.first;
             int  c = temp.second;
             board[r][c] = BLANK;
             Oldest_PlayerO.pop();
         }
     }

    ++n_moves;
    return true;
}

bool InifinteXO_Board::is_win(const Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool InifinteXO_Board::is_draw(const Player<char>& player) const {
    return false;
}

vector<Move<char>> InifinteXO_Board::get_valid_moves(char symbol) const {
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



// ==================== infinity_XO_ConsoleUI ====================


InifinteXO_ConsoleUI::InifinteXO_ConsoleUI()
   :  ConsoleUI<char>(3) {
}



array<shared_ptr<Player<char>>, 2> InifinteXO_ConsoleUI::setup_players() {
  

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
             players[1] = make_shared<RandomPlayer<char>>(name2, 'O' );
             break;
             
        }
    return players;
}

   


optional<Move<char>> InifinteXO_ConsoleUI::get_human_move(const Player<char>& player) {
  
        int x, y;
        cout << "\n" << player.get_name() << " (" << player.get_symbol()<< "), Enter Valid Posistion in Grid (0 to 2): ";

        while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
        }

        return Move<char>(x, y, player.get_symbol());
    
}
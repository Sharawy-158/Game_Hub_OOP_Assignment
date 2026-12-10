#include "WORD XO.h"

// ==================== XOBoard ====================

WordXO_Board::WordXO_Board() 
	: Board<char>(3, 3, BLANK) {
    ifstream fin("All_Three_words.txt", ios::in);
    if (!fin) {
        cerr << "Error: could not open All_Three_words.txt\n";
        return;
    }
    string s;
    while (fin >> s) {
        filewords.push_back(s.substr(0, 3));
    }
}


bool WordXO_Board::update_board(const Move<char>& move){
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

bool WordXO_Board::Is_3Word_Exist( char s1 , char s2 , char s3) const {

    string s = "";
    s.push_back(toupper(s1));
    s.push_back(toupper(s2));
    s.push_back(toupper(s3));

  
    for (int i = 0; i < WordXO_Board::filewords.size(); ++i) {
        if (s == filewords[i])
            return true;
    }
    return false;

}

bool WordXO_Board::is_win(const Player<char>& player) const {

    for (int i = 0; i < 3; ++i) {
        if (WordXO_Board::Is_3Word_Exist( board[i][0]  ,  board[i][1] ,  board[i][2] )
        || (WordXO_Board::Is_3Word_Exist( board[0][i]  ,  board[1][i] ,  board[2][i] )
           )   
           ) 
            return true;
 
    }

    return (WordXO_Board::Is_3Word_Exist(  board[0][0] , board[1][1] , board[2][2])    )
        || (WordXO_Board::Is_3Word_Exist(  board[0][2] , board[1][1] , board[2][0])    );
}

bool WordXO_Board::is_draw(const Player<char>& player) const {
    return n_moves == 9 && !(is_win(player) );
}

vector<Move<char>> WordXO_Board::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < columns; j++)
        {
            if (board[i][j] == BLANK)
            {
                for (char c = 'A'; c <= 'Z'; c++) {
                    moves.push_back(Move<char>(i, j, c));
                }
            }
        }
    }
    return moves;
}



// ==================== XOConsoleUI ====================

WordXO_ConsoleUI::WordXO_ConsoleUI()
    : ConsoleUI<char>(3) {
}


array<shared_ptr<Player<char>>, 2> WordXO_ConsoleUI::setup_players() {

    array<shared_ptr<Player<char>>, 2>players;

    string name1 = prompt_player_name("player 1");
    PlayerType type1 = prompt_player_type("Player 1");
    switch (type1)
    {
    case PlayerType::HUMAN:
        players[0] = make_shared<Player<char>>(name1, '1', PlayerType::HUMAN);
        break;
    default:
        players[0] = make_shared<RandomPlayer<char>>(name1 ,'1');
        break;
    }

    string name2 = prompt_player_name("player 2");
    PlayerType type2 = prompt_player_type("Player 2");
    switch (type2)
    {
    case PlayerType::HUMAN:
        players[1] = make_shared<Player<char>>(name2, '2', PlayerType::HUMAN);
        break;
    default:
        players[1] = make_shared<RandomPlayer<char>>(name2 , '2');
        break;
    }

    return players;
}

optional<Move<char>> WordXO_ConsoleUI::get_human_move(const Player<char>& player) {

    int x, y; string sym;
    cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), Enter Valid Posistion in Grid (0 to 2): ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

   
    cout << "\nEnter One Letter From (A_Z) or (a_z): ";
    while (!getline(cin >> ws, sym) || sym.size() != 1 || !isalpha(static_cast<unsigned char>(sym[0])) ) {
        std::cin.clear();   
        std::cout << "Invalid input. Please Enter One Letter From A_Z or a_z only: ";
    }

    char s = sym[0];
    return Move<char>(x, y, toupper(s));

}


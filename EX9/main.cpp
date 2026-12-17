#include <iostream>
#include <limits>
using namespace std;

class TicTacToe {
private:
    char board[9];
    int currentPlayer;

    char getMark(int player) const {
        return (player == 1) ? 'X' : 'O';
    }

    void displayBoard() const {
        cout << "-- Tic Tac Toe -- CSIE@CGU" << endl;
        cout << "Player 1 (X) - Player 2 (O)" << endl << endl;
        cout << "     |     |     " << endl;
        cout << "  " << board[0] << "  |  " << board[1] << "  |  " << board[2] << endl;
        cout << "_____|_____|_____" << endl;
        cout << "     |     |     " << endl;
        cout << "  " << board[3] << "  |  " << board[4] << "  |  " << board[5] << endl;
        cout << "_____|_____|_____" << endl;
        cout << "     |     |     " << endl;
        cout << "  " << board[6] << "  |  " << board[7] << "  |  " << board[8] << endl;
        cout << "     |     |     " << endl << endl;
    }

    // 回傳 1: 有人獲勝, 0: 和局, -1: 遊戲進行中
    int checkWin() const {
        const int winLines[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, // 橫列
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, // 直行
            {0, 4, 8}, {2, 4, 6}             // 對角線
        };

        for (int i = 0; i < 8; i++) {
            int a = winLines[i][0];
            int b = winLines[i][1];
            int c = winLines[i][2];
            if (board[a] == board[b] && board[b] == board[c]) {
                return 1;
            }
        }

        for (int i = 0; i < 9; i++) {
            if (board[i] != 'X' && board[i] != 'O') {
                return -1;
            }
        }

        return 0;
    }

    bool placeMark(int choice) {
        if (choice < 1 || choice > 9) {
            return false;
        }
        int idx = choice - 1;
        if (board[idx] == 'X' || board[idx] == 'O') {
            return false;
        }
        board[idx] = getMark(currentPlayer);
        return true;
    }

public:
    TicTacToe() {
        for (int i = 0; i < 9; i++) {
            board[i] = static_cast<char>('1' + i);
        }
        currentPlayer = 1;
    }

    void run() {
        int status = -1;
        bool invalidInput = false;

        while (status == -1) {
            if (invalidInput) {
                cout << "請重新輸入下一步" << endl;
                invalidInput = false;
            }
            displayBoard();

            int choice;
            cout << "Player " << currentPlayer << ", 請輸入『1~9』的數字：";
            cin >> choice;

            if (cin.fail()) {
                if (cin.eof()) {
                    return;
                }
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                invalidInput = true;
                continue;
            }

            if (!placeMark(choice)) {
                invalidInput = true;
                continue;
            }

            status = checkWin();
            if (status == -1) {
                currentPlayer = (currentPlayer == 1) ? 2 : 1;
            }
        }

        displayBoard();
        if (status == 1) {
            cout << "==>Player " << currentPlayer << " win" << endl;
        } else {
            cout << "==>Game draw" << endl;
        }
    }
};

int main() {
    TicTacToe game;
    game.run();
    return 0;
}

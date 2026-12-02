
#include <iostream>
using namespace std;

char board[3][3] = {
    {'1','2','3'},
    {'4','5','6'},
    {'7','8','9'}
};

void displayBoard()
{
    cout << "\n";
    for (int i = 0; i < 3; i++)
    {
        cout << " ";
        for (int j = 0; j < 3; j++)
        {
            cout << board[i][j];
            if (j < 2)
                cout << " | ";
        }
        cout << endl;

        if (i < 2)
            cout << "---+---+---" << endl;
    }
}

bool checkWin()
{
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
            return true;

        if (board[0][i] == board[1][i] &&
            board[1][i] == board[2][i])
            return true;
    }

    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
        return true;

    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
        return true;

    return false;
}

int main()
{
    int choice;
    char player = 'X';
    int moves = 0;

    cout << "===== TIC TAC TOE GAME =====" << endl;

    while (moves < 9)
    {
        displayBoard();

        cout << "\nPlayer " << player;
        cout << ", enter position (1-9): ";
        cin >> choice;

        if (choice < 1 || choice > 9)
        {
            cout << "Invalid position! Try again." << endl;
            continue;
        }

        int row = (choice - 1) / 3;
        int col = (choice - 1) % 3;

        if (board[row][col] == 'X' ||
            board[row][col] == 'O')
        {
            cout << "Position already occupied! Try again." << endl;
            continue;
        }

        board[row][col] = player;
        moves++;

        if (checkWin())
        {
            displayBoard();
            cout << "\nPlayer " << player << " Wins!" << endl;
            return 0;
        }

        if (player == 'X')
            player = 'O';
        else
            player = 'X';
    }

    displayBoard();
    cout << "\nGame Draw!" << endl;

    return 0;
}

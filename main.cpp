#include <iostream>
#include <windows.h>

void initBoard(char arr[][3], int rows);
void showBoard(char arr[][3], int rows);
void changeBoard(char arr[][3], int rows, int move, char moveChar);
char gameResult(char arr[][3], int rows);

int main() {
    SetConsoleOutputCP(CP_UTF8);

    std::cout << "Добро пожаловать в крестики нолики.\n" <<
        "Первый и второй игрок меняются и по очереди вводят значения.\n" <<
        "У кого первее получается совпадение - тот и выиграл\n" <<
        "Клетки, которые помечены как \"*\" это пустые клетки\n" << std::endl;

    int const ROWS = 3;
    int const COLS = 3;

    int move = 0;
    char moveChar = 'O';

    char board[ROWS][COLS];

    initBoard(board, ROWS);
    showBoard(board, ROWS);

    while (true) {
        char winner = gameResult(board, ROWS);

        switch (moveChar) {
            case 'X':
                moveChar = 'O';
                break;
            case 'O':
                moveChar = 'X';
                break;
        }

        if (winner == 'X' || winner == 'O') {
            std::cout << "Выиграл " << winner << std::endl;
            break;
        }

        if (winner == 'D') {
            std::cout << "\nНичья" << std::endl;
            break;
        }

        std::cout << "\n" << moveChar << " выберите клетку от одного от девяти включительно: ";
        std::cin >> move;

        if (move >= 10 || move <= 0) {
            std::cout << "\nВы ввели неккоректный ход. Он будет проигнорирован." << std::endl;
        }

        std::cout << "\nВы выбрали клетку с номером " << move << std::endl;

        changeBoard(board, ROWS, move, moveChar);

        showBoard(board, ROWS);
    }

    system("pause");
}

void initBoard(char arr[][3], int rows) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < 3; j++) {
            arr[i][j] = '*';
        }
    }
}

void showBoard(char arr[][3], int rows) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < 3; j++) {
            std::cout << " " << arr[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

void changeBoard(char arr[][3], int rows, int move, char moveChar) {
    int row = (move - 1) / 3;
    int col = (move - 1) % 3;

    if (arr[row][col] != 'X' && arr[row][col] != 'O') {
        arr[row][col] = moveChar;
    }
}

char gameResult(char arr[][3], int rows) {
    for (int i = 0; i < 3; i++) {
        if (arr[i][0] != '*' && arr[i][0] == arr[i][1] && arr[i][1] == arr[i][2]) {
            return arr[i][0];
        }
    }

    for (int j = 0; j < 3; j++) {
        if (arr[0][j] != '*' && arr[0][j] == arr[1][j] && arr[1][j] == arr[2][j]) {
            return arr[0][j];
        }
    }

    if (arr[0][0] != '*' && arr[0][0] == arr[1][1] && arr[1][1] == arr[2][2]) {
        return arr[0][0];
    }

    if (arr[0][2] != '*' && arr[0][2] == arr[1][1] && arr[1][1] == arr[2][0]) {
        return arr[0][2];
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (arr[i][j] == '*') {
                return 'N';
            }
        }
    }

    return 'D';
}
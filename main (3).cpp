#include <iostream>  // Подключение библиотеки для ввода/вывода
using namespace std;

// Глобальные переменные
char board[3][3];         // Игровое поле 3x3
char currentPlayer = 'X'; // Текущий игрок ('X' или 'O')
int gameMode = 1;         // Режим игры: 1 - два игрока, 2 - против компьютера

/*
    Функция: initializeBoard
    Назначение: инициализация игрового поля пробелами
*/
void initializeBoard() {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            board[i][j] = ' ';
}

/*
    Функция: printBoard
    Назначение: вывод игрового поля в консоль
*/
void printBoard() {
    cout << "\n";
    for (int i = 0; i < 3; ++i) {
        cout << " ";
        for (int j = 0; j < 3; ++j) {
            cout << board[i][j];
            if (j < 2) cout << " | ";
        }
        if (i < 2) cout << "\n-----------\n";
    }
    cout << "\n\n";
}

/*
    Функция: placeMark
    Параметры: строка и столбец, символ игрока
    Назначение: делает ход, если клетка свободна
    Возвращает: true — если ход сделан, false — если клетка занята
*/
bool placeMark(int row, int col, char symbol) {
    if (row < 0 || row > 2 || col < 0 || col > 2 || board[row][col] != ' ')
        return false;
    board[row][col] = symbol;
    return true;
}

/*
    Функция: checkWin
    Назначение: проверяет, победил ли игрок
    Параметр: символ игрока ('X' или 'O')
    Возвращает: true — победа, false — нет
*/
bool checkWin(char symbol) {
    for (int i = 0; i < 3; ++i)
        if ((board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) ||
            (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol))
            return true;

    if ((board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) ||
        (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol))
        return true;

    return false;
}
/*
    Функция: checkDraw
    Назначение: проверяет ничью (все клетки заняты)
    Возвращает: true — ничья, false — ещё можно играть
*/
bool checkDraw() {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == ' ')
                return false;
    return true;
}

/*
    Функция: computerMove
    Назначение: логика - сначала попытка победы, затем блокировка игрока, затем первый свободный ход
*/
void computerMove() {
    // 1. Попытка победить
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == ' ') {
                board[i][j] = 'O';
                if (checkWin('O')) return;
                board[i][j] = ' ';
            }

    // 2. Блокировка игрока
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == ' ') {
                board[i][j] = 'X';
                if (checkWin('X')) {
                    board[i][j] = 'O';
                    return;
                }
                board[i][j] = ' ';
            }

    // 3. Ход в первую доступную клетку
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == ' ') {
                board[i][j] = 'O';
                return;
            }
}

/*
    Функция: chooseGameMode
    Назначение: выводит меню и сохраняет выбранный пользователем режим игры
*/
void chooseGameMode() {
    cout << "Выберите режим игры:\n";
    cout << "1. Два игрока (X vs O)\n";
    cout << "2. Против компьютера\n";
    cout << "Введите 1 или 2: ";
    cin >> gameMode;

    while (gameMode != 1 && gameMode != 2) {
        cout << "Неверный выбор. Введите 1 или 2: ";
        cin >> gameMode;
    }
}
/*
    Функция: main
    Назначение: основной игровой цикл. Обрабатывает взаимодействие с игроком 
*/
int main() {
    chooseGameMode();       // Выбор режима
    initializeBoard();      // Инициализация поля
    int row, col;           // Переменные для ввода координат
    bool gameRunning = true;

    // Информация о выбранном режиме
    if (gameMode == 1)
        cout << "\nРежим: два игрока (X против O)\n";
    else
        cout << "\nРежим: игрок (X) против компьютера (O)\n";

    // Основной игровой цикл
    while (gameRunning) {
        printBoard();  // Показ текущего состояния поля

        // Ход ИИ или игрока
        if (gameMode == 2 && currentPlayer == 'O') {
            cout << "Ход компьютера...\n";
            computerMove();
        } else {
            cout << "Игрок " << currentPlayer << ", введите строку и столбец (0-2): ";
            cin >> row >> col;

            if (!placeMark(row, col, currentPlayer)) {
                cout << "Неверный ход. Попробуйте снова.\n";
                continue;
            }
        }

        // Проверка победы
        if (checkWin(currentPlayer)) {
            printBoard();
            if (gameMode == 2 && currentPlayer == 'O')
                cout << "Компьютер победил!\n";
            else
                cout << "Игрок " << currentPlayer << " победил!\n";
            break;
        }

        // Проверка на ничью
        if (checkDraw()) {
            printBoard();
            cout << "Ничья!\n";
            break;
        }

        // Смена игрока
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    return 0;
}
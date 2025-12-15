#include "tictactoe.h"
#include "ui_tictactoe.h"
#include <QRandomGenerator>
#include <QMessageBox>

// Конструктор главного окна
TicTacToe::TicTacToe(QWidget *parent) : QMainWindow(parent), ui(new Ui::TicTacToe)
{
    ui->setupUi(this);

    // Соединяем сигналы кликов на кнопках с соответствующим слотом
    for (int i = 0; i < 9; ++i)
    {
        // Находим кнопку по имени (btn0, btn1, ..., btn8)
        QPushButton *btn = findChild<QPushButton*>(QString("btn%1").arg(i));
        if (btn) connect(btn, &QPushButton::clicked, this, &TicTacToe::onCellClicked);
    }

    // Случайным образом выбираем, кто ходит первым (X или O)
    currentPlayer = QRandomGenerator::global()->bounded(2) ? Player::X : Player::O;

    // Инициализируем игровое поле
    resetGame();
}

// Деструктор
TicTacToe::~TicTacToe()
{
    delete ui;
}

// Обработчик клика на игровой ячейке
void TicTacToe::onCellClicked()
{
    // Получаем указатель на кнопку, которая отправила сигнал
    QPushButton *btn = qobject_cast<QPushButton*>(sender());

    // Если кнопка не найдена или уже содержит текст (X/O), игнорируем клик
    if (!btn || !btn->text().isEmpty()) return;

    // Извлекаем индекс кнопки из её имени и преобразуем в координаты строки/столбца
    int index = btn->objectName().right(1).toInt();
    int row = index / 3;  // Целочисленное деление для получения строки
    int col = index % 3;  // Остаток от деления для получения столбца

    // Устанавливаем текст на кнопке в зависимости от текущего игрока
    btn->setText(currentPlayer == Player::X ? "X" : "O");

    // Обновляем внутреннее представление игрового поля
    board[row][col] = currentPlayer;

    // Уменьшаем количество оставшихся ходов
    movesLeft--;

    // Проверяем, есть ли победитель
    Player winner = checkWinner();

    if (winner != Player::Empty)  // Если есть победитель
    {
        // Увеличиваем счетчик побед соответствующего игрока
        if (winner == Player::X) xWins++;
        else oWins++;

        // Показываем сообщение о победе
        showGameOver(winner == Player::X ? "Победили крестики!" : "Победили нолики!");
    }
    else if (movesLeft == 0)  // Если ходов не осталось - ничья
    {
        showGameOver("Ничья!");
    }
    else  // Игра продолжается
    {
        // Смена текущего игрока
        currentPlayer = (currentPlayer == Player::X) ? Player::O : Player::X;

        // Обновление интерфейса
        updateUI();
    }
}

// Проверка наличия победителя
TicTacToe::Player TicTacToe::checkWinner()
{
    for (int i = 0; i < 3; ++i)
    {
        // Проверка строк
        if (board[i][0] != Player::Empty && board[i][0] == board[i][1] && board[i][0] == board[i][2]) return board[i][0];

        // Проверка столбцов
        if (board[0][i] != Player::Empty && board[0][i] == board[1][i] && board[0][i] == board[2][i]) return board[0][i];
    }

    // Проверка главной диагонали
    if (board[0][0] != Player::Empty && board[0][0] == board[1][1] && board[0][0] == board[2][2]) return board[0][0];

    // Проверка побочной диагонали
    if (board[0][2] != Player::Empty && board[0][2] == board[1][1] && board[0][2] == board[2][0]) return board[0][2];

    // Если победителя нет, возвращаем Player::Empty
    return Player::Empty;
}

// Обновление элементов пользовательского интерфейса
void TicTacToe::updateUI()
{
    // Обновляем информацию об оставшихся ходах
    ui->lblMoves->setText(QString("Оставшееся количество ходов: %1").arg(movesLeft));

    // Обновляем информацию о текущем игроке
    ui->lblCurrent->setText(currentPlayer == Player::X ? "Ход: Крестики (X)" : "Ход: Нолики(O)");

    // Обновляем счетчики побед
    ui->lblXWins->setText(QString("X: %1").arg(xWins));
    ui->lblOWins->setText(QString("O: %1").arg(oWins));
}

// Сброс игры к начальному состоянию
void TicTacToe::resetGame()
{
    // Очищаем внутреннее представление игрового поля
    for (auto &row : board)
        for (auto &cell : row)
            cell = Player::Empty;

    // Очищаем текст на всех кнопках игрового поля
    for (int i = 0; i < 9; ++i)
    {
        QPushButton *btn = findChild<QPushButton*>(QString("btn%1").arg(i));
        if (btn) btn->setText("");
    }

    // Сбрасываем количество ходов и обновляем интерфейс
    movesLeft = 9;
    updateUI();
}

// Отображение диалога окончания игры
void TicTacToe::showGameOver(const QString &message)
{
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Игра окончена");

    // HTML-форматирование для центрирования текста и переноса строки
    msgBox.setText("<p align='center'>" + message + "<br>Вы хотите начать заново или выйти?</p>");

    msgBox.setIcon(QMessageBox::Question);

    // Добавляем кнопки в диалог
    QPushButton *btnRestart = msgBox.addButton("Заново", QMessageBox::AcceptRole);
    QPushButton *btnQuit    = msgBox.addButton("Выйти", QMessageBox::DestructiveRole);

    msgBox.exec(); // Показываем диалог модально

    // Определяем, какая кнопка была нажата
    QPushButton *clicked = qobject_cast<QPushButton*>(msgBox.clickedButton());

    if (clicked == btnRestart) resetGame();  // Перезапуск игры
    else if (clicked == btnQuit) close();    // Закрытие приложения
}

// Вспомогательный метод для получения кнопки по координатам
QPushButton* TicTacToe::getButton(int row, int col)
{
    // Преобразуем координаты строки и столбца в индекс кнопки
    return findChild<QPushButton*>(QString("btn%1").arg(row * 3 + col));
}

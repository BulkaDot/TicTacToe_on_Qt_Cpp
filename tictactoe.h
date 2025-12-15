#ifndef TICTACTOE_H
#define TICTACTOE_H

#include <QMainWindow>
#include <QPushButton>

QT_BEGIN_NAMESPACE
namespace Ui {
class TicTacToe;
}
QT_END_NAMESPACE

class TicTacToe : public QMainWindow
{
    Q_OBJECT

public:
    TicTacToe(QWidget *parent = nullptr);
    ~TicTacToe();

private slots:
    // Слот, вызываемый при клике на игровую ячейку
    void onCellClicked();

private:
    Ui::TicTacToe *ui;

    enum class Player { Empty, X, O }; // Перечисление для представления состояния игровой клетки
    Player board[3][3];   // Игровое поле 3x3
    Player currentPlayer; // Текущий игрок (X или O)

    // Количество оставшихся ходов
    int movesLeft;

    // Счетчики побед
    int xWins = 0;
    int oWins = 0;

    QPushButton* getButton(int row, int col); // Получение кнопки по координатам
    Player checkWinner();                     // Проверка наличия победителя
    void updateUI();                          // Обновление интерфейса
    void resetGame();                         // Сброс игры к начальному состоянию
    void showGameOver(const QString &message); // Показ диалога окончания игры
};
#endif // TICTACTOE_H

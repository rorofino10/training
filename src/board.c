#include "board.h"

#define MAX(a, b) (((a) > (b)) ? (a) : (b))

void BoardSetPos(Board *board, int i, int j, BoardPlayer player)
{
    if (i >= BOARD_SIZE || j >= BOARD_SIZE || player == None)
        return;
    uint64_t newBoard = 1 << ((BOARD_SIZE * i) + j);
    switch (player)
    {
    case X:
        board->x_bitboard = board->x_bitboard | newBoard;
        break;
    case O:
        board->o_bitboard = board->o_bitboard | newBoard;
        break;
    default:
        return;
    }
}

BoardPlayer BoardGetPos(Board *board, int i, int j)
{
    if (i >= BOARD_SIZE || j >= BOARD_SIZE)
        return None;
    uint64_t newBoard = 1 << ((BOARD_SIZE * i) + j);
    if (board->x_bitboard & newBoard)
        return X;
    if (board->o_bitboard & newBoard)
        return O;
    return None;
}
BoardState BoardCheckWinVertical(Board *board, int row, int col, BoardPlayer player)
{
    // Check Vertical
    int max_ammount_in_a_row = 1;
    int curr_ammount = 0;
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        BoardPlayer player_in_pos = BoardGetPos(board, i, col);
        if (player_in_pos == None)
            break;
        if (player_in_pos == player)
        {
            curr_ammount++;
            max_ammount_in_a_row = MAX(max_ammount_in_a_row, curr_ammount);
        }
        else
        {
            curr_ammount = 0;
        }
    }
    if (max_ammount_in_a_row >= CONNECTED_NEEDED_FOR_WIN)
    {
        board->state = ENDED;
        return ENDED;
    }
    return ONGOING;
}
BoardState BoardCheckWinHorizontal(Board *board, int row, int col, BoardPlayer player)
{
    // Check Vertical
    int max_ammount_in_a_row = 1;
    int curr_ammount = 0;
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        BoardPlayer player_in_pos = BoardGetPos(board, row, i);
        if (player_in_pos == player)
        {
            curr_ammount++;
            max_ammount_in_a_row = MAX(max_ammount_in_a_row, curr_ammount);
        }
        else
        {
            curr_ammount = 0;
        }
    }
    if (max_ammount_in_a_row >= CONNECTED_NEEDED_FOR_WIN)
    {
        board->state = ENDED;
        return ENDED;
    }
    return ONGOING;
}

void BoardCheckWin(Board *board, int row, int col, BoardPlayer player)
{
    if (BoardCheckWinVertical(board, row, col, player) == ENDED)
        return;
    if (BoardCheckWinHorizontal(board, row, col, player) == ENDED)
        return;
}

void InitBoard(Board *board)
{
    board->x_bitboard = 0;
    board->o_bitboard = 0;
    board->state = ONGOING;
}

void SetBoard(Board *board, uint64_t bitboard, BoardPlayer player)
{
    switch (player)
    {
    case X:
        board->x_bitboard = bitboard;
        break;
    case O:
        board->o_bitboard = bitboard;
    default:
        break;
    }
}

void PrintBoard(Board *board)
{
    switch (board->state)
    {
    case ONGOING:
        printf("State: ONGOING\n");
        break;
    case ENDED:
        printf("State: ENDED\n");
        break;
    }
    uint64_t curr_x_board = board->x_bitboard;
    uint64_t curr_o_board = board->o_bitboard;

    for (size_t i = 0; i < BOARD_SIZE; i++)
    {
        for (size_t j = 0; j < BOARD_SIZE; j++)
        {
            if (curr_x_board & 1)
            {
                putchar('X');
            }
            else if (curr_o_board & 1)
            {
                putchar('O');
            }
            else
                putchar('_');
            curr_x_board = curr_x_board >> 1;
            curr_o_board = curr_o_board >> 1;
        }
        putchar('\n');
    }
}

MoveResult BoardMove(Board *board, int col, BoardPlayer player)
{
    int row = 0;
    for (row = 0; row < BOARD_SIZE; row++)
    {
        BoardPlayer row_player = BoardGetPos(board, row, col);
        if (row_player == None)
            break;
    }
    if (row == BOARD_SIZE)
        return INVALID_MOVE;
    BoardSetPos(board, row, col, player);
    BoardCheckWin(board, row, col, player);

    return VALID_MOVE;
}

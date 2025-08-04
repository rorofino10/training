
#ifndef BOARD_H
#define BOARD_H

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

#define BOARD_SIZE 8
#define CONNECTED_NEEDED_FOR_WIN 4
typedef enum BoardState
{
    ENDED,
    ONGOING
} BoardState;

typedef enum BoardPlayer
{
    None,
    X,
    O,
} BoardPlayer;
typedef enum MoveResult
{
    INVALID_MOVE,
    VALID_MOVE
} MoveResult;

typedef struct Board
{
    uint64_t x_bitboard;
    uint64_t o_bitboard;
    BoardState state;
} Board;

MoveResult BoardMove(Board *board, int col, BoardPlayer player);
void InitBoard(Board *board);
void SetBoard(Board *board, uint64_t bitboard, BoardPlayer player);
void PrintBoard(Board *board);
#endif

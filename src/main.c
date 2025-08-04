#include <stdio.h>
#include <stdlib.h>
#include "stack.h"
#include "board.h"
#define INPUT_FILE 2

int main(int argc, char **argv)
{
    Board board;
    InitBoard(&board);
    // uint64_t newBoard = 0b1000000010000000100000001000000010000000100000001000000010000000;
    // SetBoard(&board, newBoard, X);
    BoardMove(&board, 0, X);
    BoardMove(&board, 0, X);
    BoardMove(&board, 0, X);
    BoardMove(&board, 0, O);
    BoardMove(&board, 0, X);
    BoardMove(&board, 1, X);
    BoardMove(&board, 2, X);
    BoardMove(&board, 3, X);
    PrintBoard(&board);

    return 0;
}
// int main(int argc, char **argv)
// {
//     if (argc < INPUT_FILE)
//         exit(EXIT_FAILURE);
//     char *program = argv[1];
//     FILE *file;
//     if ((file = fopen(program, "r")) == NULL)
//     {
//         printf("%s: can't open file %s\n", argv[0], program);
//         exit(EXIT_FAILURE);
//     }
//     int result = checkFile(file);
//     printf("%d", result);
//     fclose(file);
//     return 0;
// }

int checkFile(FILE *file)
{
    Stack stack;
    StackInit(&stack);

    char curr;
    int col = 0;
    int line = 0;
    while ((curr = getc(file)) != EOF)
    {
        switch (curr)
        {
        case '(':
        case '{':
            append_stack(&stack, curr);
            break;
        case '\'':
            char last;
            if (empty(&stack))
            {
                append_stack(&stack, curr);
            }
            else if (((last = pop_stack(&stack)) != '\''))
            {
                append_stack(&stack, last);
                append_stack(&stack, curr);
            }
            break;
        case ')':
            if (empty(&stack) || (pop_stack(&stack) != '('))
            {
                printf("Invalid char: %c at Ln: %d, Col: %d", curr, line, col);
                StackUnload(&stack);
                return EXIT_FAILURE;
            }
            break;
        case '}':
            if (empty(&stack) || (pop_stack(&stack) != '{'))
            {
                printf("Invalid char: %c at Ln: %d, Col: %d", curr, line, col);

                StackUnload(&stack);
                return EXIT_FAILURE;
            }
            break;
        case '\n':
            line++;
            col = 0;
            break;
        default:
            col++;
            break;
        }
    }
    if (empty(&stack))
    {
        StackUnload(&stack);
        return EXIT_SUCCESS;
    }

    printf("%d unclosed %c", size(&stack), pop_stack(&stack));

    StackUnload(&stack);
    return EXIT_FAILURE;
}

typedef struct {
    char data[0x54];
} Cell;

extern Cell *func_021710(unsigned int row, int column);

int func_021ED8(unsigned int row, int column)
{
    return *(int *)(func_021710(row, column)->data + 0x50) != 0;
}

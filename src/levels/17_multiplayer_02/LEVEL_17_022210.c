typedef struct {
    char data[0x54];
} Cell;

extern Cell *func_021A48(unsigned int row, int column);

int func_022210(unsigned int row, int column)
{
    return *(int *)(func_021A48(row, column)->data + 0x50) != 0;
}

typedef struct {
    char data[0x54];
} Cell;

extern Cell *func_01EDC8(unsigned int row, int column);

int func_01F590(unsigned int row, int column)
{
    return *(int *)(func_01EDC8(row, column)->data + 0x50) != 0;
}

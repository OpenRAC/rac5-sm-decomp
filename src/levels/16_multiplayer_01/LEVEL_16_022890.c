typedef struct {
    char data[0x54];
} Cell;

extern Cell *func_0220C8(unsigned int row, int column);

int func_022890(unsigned int row, int column)
{
    return *(int *)(func_0220C8(row, column)->data + 0x50) != 0;
}

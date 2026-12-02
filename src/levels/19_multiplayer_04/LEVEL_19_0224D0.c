typedef struct {
    char data[0x54];
} Cell;

extern Cell *func_021D08(unsigned int row, int column);

int func_0224D0(unsigned int row, int column)
{
    return *(int *)(func_021D08(row, column)->data + 0x50) != 0;
}

/*
 * Isolated SN link reproduces all 48 bytes.
 * Start from accepted LEVEL_16_022C28. Reconcile the two getter declarations
 * and existing caller types, especially the pointer return and arguments in
 * LEVEL_20_01EF38.c.
 */
/* LEVEL_20.REL:0x01F8D0. Forward the caller's column to the cell lookup. */
typedef struct {
    char data[0x54];
} Cell;

extern Cell *func_01EDC8(unsigned int row, int column);

int func_01F8D0(unsigned int index, int column)
{
    if (index < 25)
        return *(int *)(func_01EDC8(index, column)->data + 0x3c);
    return -1;
}

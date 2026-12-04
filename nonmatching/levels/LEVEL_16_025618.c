/* LEVEL_16.REL USA 0x025618.
 * Isolated pinned route, GNU EE assembler. 292/248 linked bytes, 68 unequal words, first +0x0.
 * Use the related set/clear helpers to recover the common ring layout and recheck the row argument ABI before revisiting the search schedule.
 */
typedef struct {
    char pad00[0x864];
    unsigned int rows[8];
    unsigned int row_aux[8];
} Owner;

typedef struct {
    char data[0x54];
} Cell;

extern Owner *D_001A1AB4;
extern unsigned int D_001A1AC0[8];
extern int D_001A1AE0;
extern int func_0255B0(int row, int column);
extern void *func_021F50(unsigned int row, int column);
extern int func_022010(void *row);
extern Cell *func_0220C8(unsigned int row, int column);

unsigned int func_025618(int row, int column)
{
    int index = func_0255B0(row, column);
    unsigned int attempt;
    unsigned int current;

    index = index < 0 ? 0 : index + 1;
    for (attempt = 0; attempt < 8; attempt++, index++) {
        if (index > 8)
            index = 0;
        /* The original wrap test permits index 8, which reads the next word. */
        if (index == 8)
            current = column ? (unsigned int)D_001A1AE0 : D_001A1AB4->row_aux[0];
        else
            current = column ? D_001A1AC0[index] : D_001A1AB4->rows[index];
        if (func_021F50(current, column) == 0)
            continue;
        if (func_022010((void *)current) == 0)
            return current;
        if (*(int *)(func_0220C8(current, column)->data + 0x40) != 0)
            return current;
    }
    return 0;
}

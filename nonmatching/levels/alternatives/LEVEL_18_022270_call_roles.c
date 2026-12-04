/* USA LEVEL_18.REL:0x022270.
 * Locally exact 48-byte body, pinned/gnu-ee-trial -O2 -G0.
 * Forwards the live column to the table getter and follows the accepted
 * LEVEL_16:0x022C28 guard structure. Review the accepted caller declarations
 * and placement bindings.
 */
typedef struct {
    char data[0x54];
} Cell;

extern Cell *func_021710(unsigned int row, int column);

int func_022270(unsigned int row, int column)
{
    if (row < 25)
        return *(int *)(func_021710(row, column)->data + 0x3c);
    return -1;
}

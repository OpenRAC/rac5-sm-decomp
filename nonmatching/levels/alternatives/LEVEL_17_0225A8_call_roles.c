/* USA LEVEL_17.REL:0x0225A8, 48-byte table getter.
 * Pinned GNU EE links all 48 bytes with the live column forwarded.
 * The guard and ABI follow the accepted LEVEL_16:0x022C28 control.
 * Reopen with a placement-local cell getter binding and reconciliation
 * of accepted callers that pass or consume the result as a pointer.
 */
typedef struct {
    char data[0x54];
} Cell;

extern Cell *func_021A48(unsigned int row, int column);

int func_0225A8(unsigned int index, int column)
{
    if (!(index >= 25))
        return *(int *)((char *)func_021A48(index, column) + 0x3c);
    return -1;
}

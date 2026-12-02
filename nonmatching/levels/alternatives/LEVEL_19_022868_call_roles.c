/* LEVEL_19.REL:0x022868, 48-byte body.
 * The unsigned row guard returns -1 and the valid path forwards the column unchanged. This form has an accepted copy at LEVEL_16:0x022C28.
 * The isolated pinned link is byte-exact at this placement.
 * Review the caller that declares a pointer return and qualify the table getter binding before reusing the accepted source.
 */
struct Cell {
    char pad00[0x3c];
    int value;
    char pad40[0x14];
};

extern struct Cell *func_021D08(unsigned int row, int column);

int func_022868(unsigned int row, int column)
{
    int value;

    if (row >= 25)
        value = -1;
    else
        value = func_021D08(row, column)->value;
    return value;
}

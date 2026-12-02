/*
 * Isolated SN link, pinned (-O2 -G0). 508 bytes for a 528-byte body.
 * 118 differing words, first at +0x10.
 * Confirm the recursive subblock pointer lifetimes around the two
 * dispatch orders.
 */
/* USA boot: recursive FFT subtransform dispatcher and twiddle-table setup. */
extern void func_01EB8188(int, float *, const float *);
extern void func_01EB7E08(int, float *, const float *);
extern void func_01EB9E70(int, float *, int, const float *);
extern void func_01EB77B8(int, float *, int, const float *);
extern void func_01EB7AD0(int, float *, int, const float *);

void func_01EB75A8(int length, float *data, int table_size, const float *table)
{
    int quarter, sixteenth;
    float *third;

    func_01EB8188(length, data, table + table_size - length);
    if (length > 512) {
        quarter = length >> 2;
        sixteenth = quarter >> 2;
        func_01EB7E08(quarter, data, table + table_size - 2 * sixteenth);
        if (quarter > 512) {
            func_01EB9E70(sixteenth, data, table_size, table);
            func_01EB75A8(sixteenth, data + sixteenth, table_size, table);
            func_01EB9E70(sixteenth, data + 2 * sixteenth, table_size, table);
            func_01EB9E70(sixteenth, data + 3 * sixteenth, table_size, table);
        } else {
            func_01EB77B8(quarter, data, table_size, table);
        }
        func_01EB75A8(quarter, data + quarter, table_size, table);

        third = data + 2 * quarter;
        func_01EB7E08(quarter, third, table + table_size - 2 * sixteenth);
        if (quarter > 512) {
            func_01EB9E70(sixteenth, third, table_size, table);
            func_01EB75A8(sixteenth, third + sixteenth, table_size, table);
            func_01EB9E70(sixteenth, third + 2 * sixteenth, table_size, table);
            func_01EB9E70(sixteenth, third + 3 * sixteenth, table_size, table);
        } else {
            func_01EB77B8(quarter, third, table_size, table);
        }
        func_01EB75A8(quarter, data + 3 * quarter, table_size, table);
    } else {
        func_01EB7AD0(length, data, table_size, table);
    }
}

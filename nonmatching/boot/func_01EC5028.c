/* Check the three ECC bytes for one 128-byte block. */
/* USA boot. The sdk991111 route links all 280 bytes of the span with 12
 * different words, starting at byte +0x2D. Reopen when the column syndrome
 * and parity live ranges are established.
 */
extern void func_01EC4FA8(const unsigned char *data, unsigned char *ecc);

int func_01EC5028(unsigned char *data, const unsigned char *expected)
{
    unsigned char calculated[3];
    int column, row_a, row_b, row, parity, bit, count, i;

    func_01EC4FA8(data, calculated);
    column = expected[0] ^ calculated[0];
    row_a = expected[1] ^ calculated[1];
    row_b = expected[2] ^ calculated[2];
    row = row_b ^ row_a;
    bit = column >> 4;
    parity = (column & 15) ^ bit;
    if (row_b == 0 && row_a == 0 && column == 0)
        return 0;
    if (row == 127 && parity == 7) {
        data[row_b] ^= 1 << bit;
        return -1;
    }

    count = 0;
    for (i = 7; i >= 0; i--) {
        count += row & 1;
        row >>= 1;
    }
    for (i = 0; i < 4; i++) {
        count += parity & 1;
        parity >>= 1;
    }
    return count == 1 ? -2 : -3;
}

/* RAC5 role
 * Symbol: func_01EC5028
 * Name: CorrectCardBlock
 * Kind: descriptive
 * Subsystem: Memory card / Error correction
 * Confidence: high
 * Behavior: Checks 128 data bytes against three stored check bytes. Returns
 *   0 when they agree, repairs a single wrong data bit and returns -1, returns
 *   -2 when only one check bit is wrong and -3 when the error cannot be
 *   repaired.
 * Evidence: func_01EC4FA8 computes the check bytes. The page check in the
 *   function at 0x01EC5140 calls this body for each block and stops at the
 *   first negative result, also after a repair.
 * Scope: SCUS_976.15, BOOT 0x01EC5028, one placement
 */

/* USA boot 0x01EC5028, 280 bytes. */
extern void func_01EC4FA8(const unsigned char *data, unsigned char *ecc);

int func_01EC5028(unsigned char *data, const unsigned char *ecc)
{
    unsigned char computed[3];
    int column_high;
    int inverse_line;
    int line;
    int column_pairs;
    int line_pairs;
    int column;
    int wrong_bits;
    int i;

    func_01EC4FA8(data, computed);
    column = ecc[0] ^ computed[0];
    inverse_line = ecc[1] ^ computed[1];
    line = ecc[2] ^ computed[2];
    column_high = column >> 4;
    column_pairs = (column & 0xF) ^ column_high;
    line_pairs = line ^ inverse_line;

    if (line == 0 && inverse_line == 0 && column == 0)
        return 0;
    if (line_pairs == 0x7F && column_pairs == 7) {
        data[line] ^= 1 << column_high;
        return -1;
    }
    wrong_bits = 0;
    for (i = 0; i < 8; i++) {
        wrong_bits += line_pairs & 1;
        line_pairs >>= 1;
    }
    for (i = 0; i < 4; i++) {
        wrong_bits += column_pairs & 1;
        column_pairs >>= 1;
    }
    return wrong_bits == 1 ? -2 : -3;
}

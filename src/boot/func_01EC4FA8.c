/*
 * USA boot SCUS_976.15, func_01EC4FA8. Reconstructed from the retail
 * program.
 * Measured on 2 December 2026 with sdk991111, -O2 -G0, pinned GNU as and SN
 * ld.
 * Exact at the isolated link for all 124 body bytes.
 * Computes a three-byte ECC over 128 data bytes with the pinned byte-indexed
 * parity table.
 * The parity table provides both column parity and the row selection bit.
 * The output preserves the original order of the three parity bytes.
 * The boot alignment word follows the function body.
 */
extern const unsigned char D_01EFE2D8[256];

void func_01EC4FA8(const unsigned char *data, unsigned char *ecc)
{
    unsigned int line = 0;
    unsigned int inverse_line = 0;
    unsigned int column = 0;
    int i;

    for (i = 0; i < 128; ++i) {
        unsigned int parity = D_01EFE2D8[*data++];

        column ^= parity;
        if (parity & 0x80) {
            line ^= i;
            inverse_line ^= ~i;
        }
    }

    ecc[0] = ~column & 0x77;
    ecc[1] = ~inverse_line & 0x7F;
    ecc[2] = ~line & 0x7F;
}

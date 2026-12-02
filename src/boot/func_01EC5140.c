/*
 * USA boot SCUS_976.15, func_01EC5140. Reconstructed from the retail
 * program.
 * Measured on 2 December 2026 with sdk991111, -O2 -G0, pinned GNU as and SN
 * ld.
 * Exact at the isolated link for all 132 body bytes.
 * Checks complete 128-byte blocks with three ECC bytes per block. It returns
 * the first negative checker result and otherwise returns zero.
 * The per-block helper may correct one bit in the mutable data block.
 * Its negative result stops the page check immediately.
 * The boot alignment word follows the function body.
 */
extern int func_01EC5028(unsigned char *data, const unsigned char *ecc);

int func_01EC5140(int bytes, unsigned char *data, const unsigned char *ecc)
{
    int blocks = bytes / 128;
    int i;

    for (i = 0; i < blocks; ++i) {
        int result = func_01EC5028(data, ecc);

        if (result < 0)
            return result;
        data += 128;
        ecc += 3;
    }
    return 0;
}

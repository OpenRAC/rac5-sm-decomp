/* USA FRONTEND.REL:0x01C9C0, 160-byte C alternative (6 December 2026); no matching credit.
 * Copies a string to dst lowercasing ASCII capitals, stops at strlen or NUL, terminates and returns the end of the copy.
 * pinned profile, default assembler: 164/160 bytes, 8 differing words at the exit.
 * Writing the loop limit as `n - 1` with `n = strlen(src) + 1` reproduces the retail loop, including its separate copy of the limit (the retained form has 13 differing words). Retail computes the returned end address straight into the result register and exits with a plain branch; this form computes it into another register and needs an extra move.
 * Reopen with an exit form that builds the end address in the return register; separate end variables, operand orders, `&dst[n]` and int types were tried.
 */
extern int strlen(const char *);

char *func_01C9C0(char *src, char *dst)
{
    unsigned int n = strlen(src) + 1;
    unsigned int i;

    for (i = 0; i < n - 1 && src[i] != 0; i++) {
        unsigned char c = src[i];
        if ((unsigned int)(c - 'A') < 26) {
            dst[i] = c + 0x20;
        } else {
            dst[i] = c;
        }
    }
    dst += n;
    dst[-1] = 0;
    return dst;
}

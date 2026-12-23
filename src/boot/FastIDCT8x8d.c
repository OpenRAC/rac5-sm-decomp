/* RAC5 role
 * Symbol: FastIDCT8x8d
 * Name: FastIDCT8x8d
 * Kind: recovered
 * Subsystem: Bink video / Inverse transform
 * Confidence: high
 * Behavior: Transforms one 8 by 8 block of coefficients into bytes at twice
 *   the size, with the scale table of the given quality index.
 * Evidence: The boot symbol table names this address. The index selects one
 *   256-byte table at rac5_idct_tables, and func_01EB51B8 receives the output,
 *   its row step, the coefficients and the table.
 * Scope: SCUS_976.15, BOOT 0x01EB5A50, one placement
 */

/* USA boot 0x01EB5A50, 40 bytes. */
extern void func_1EB51B8(unsigned char *output, int pitch, const void *input,
                         const int *scale);
extern char rac5_idct_tables[];         /* 0x01F23F60 */

void FastIDCT8x8d(unsigned char *output, int pitch, const void *input,
                  int quality) {
    func_1EB51B8(output, pitch, input,
                 (const int *)(rac5_idct_tables + (quality << 8)));
}

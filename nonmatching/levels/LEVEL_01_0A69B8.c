/* USA LEVEL_01.REL:0x0A69B8 (84 bytes), representative placement.
 * Pinned compiler and GNU EE assembler: 84/84 linked bytes,
 * 7 differing words, first at +0x20. No matching credit.
 * The predicate calls the accepted unsigned return helper and tests three bytes.
 * Reopen with the last short-circuit branch and the result-register transfer.
 */

extern unsigned int func_0A69A8(void);
extern unsigned char D_001F68DC;
extern unsigned char D_001F68EA;
extern unsigned char D_001F68EB;

int func_0A69B8(void)
{
    unsigned long result;
    if (func_0A69A8())
        return 0;
    result = 0;
    if (D_001F68DC && D_001F68EA)
        result = !D_001F68EB;
    return result;
}

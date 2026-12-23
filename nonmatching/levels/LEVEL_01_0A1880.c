/* RAC5 role
 * Symbol: func_0A1880
 * Name: WriteVectorUpload
 * Kind: descriptive
 * Subsystem: Graphics / Display list
 * Confidence: medium
 * Behavior: Writes a GIF tag, a setter word chosen from a table and four
 *   copied quadwords to a display list, and closes the list with an end tag
 *   when the caller asks for it.
 * Evidence: The tag words, the table index and the four copies are visible
 *   in the code. Which vectors the callers send is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0A1880; 20 USA placements
 */

/* USA LEVEL_01.REL:0x0A1880, 228 bytes, 20 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 184 bytes; 48 differing words by position, 45 after alignment; first difference
 * +0x18. No matching credit.
 * Remaining difference: the two 128-bit chain tags (blocker 16).
 * Reopen when a primitive for the 128-bit packing of matching-blockers.md, blocker 16, is
 * accepted.
 */
/* LEVEL_01:0x0A1880 -- writes a GIF tag, a table-selected setter word, four copied quadwords and an optional end tag. */
typedef unsigned int QW __attribute__((mode(TI)));
typedef struct { unsigned int w; } __attribute__((packed)) PACK4;
extern int D_001F6848[];

QW *func_0A1880(QW *p, int idx, QW *src, int flag)
{
    PACK4 zero;
    int reg;
    unsigned int i;

    zero.w = 0;
    reg = D_001F6848[idx];
    if (reg >= 0) {
        *p = (QW)0x10000005;
        p++;
        *(PACK4 *)((char *)p + 0) = zero;
        *(PACK4 *)((char *)p + 4) = zero;
        *(PACK4 *)((char *)p + 8) = zero;
        *(unsigned int *)((char *)p + 12) = reg | 0x6C040000;
        p++;
        for (i = 0; i < 4; i++)
            *p++ = *src++;
        if (flag) {
            *p = (QW)0x60000000;
            p++;
        }
    }
    return p;
}

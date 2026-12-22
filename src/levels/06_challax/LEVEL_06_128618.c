/* RAC5 role
 * Symbol: func_128618
 * Name: GetLevelText
 * Kind: inferred
 * Subsystem: Text / Level names
 * Confidence: medium
 * Behavior: Returns the text for a level number from one of two key tables,
 *   chosen by the second argument. With that argument set, the numbers 15, 21
 *   and 22 are replaced by 4, 7 and 3 and the number 23 uses the fixed key
 *   0xCC. Number 24 counts as 11. Returns 0 for number 0 and for numbers above
 *   11.
 * Evidence: func_128B80 looks up a text by its key, and D_001F5B88 and
 *   D_001F5BB8 hold one key for each number. What separates the two tables is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x128618; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x128618 */
extern int D_001F5B88[];
extern int D_001F5BB8[];
extern char *func_128B80(int a);

char *func_128618(unsigned int c, int f)
{
    int arg;
    if (c == 0)
        return 0;
    if (c == 0x18)
        c = 0xB;
    if (f) {
        switch (c) {
        case 15: c = 4; break;
        case 21: c = 7; break;
        case 22: c = 3; break;
        case 23: arg = 0xCC; goto call;
        case 24: arg = 0xD1; goto call;
        }
    }
    if (c >= 12)
        return 0;
    if (f == 0)
        arg = D_001F5B88[c];
    else
        arg = D_001F5BB8[c];
call:
    return func_128B80(arg);
}

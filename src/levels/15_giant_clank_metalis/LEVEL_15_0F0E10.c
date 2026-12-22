/* RAC5 role
 * Symbol: func_0F0E10
 * Name: GetLevelText
 * Kind: inferred
 * Subsystem: Text / Level names
 * Confidence: medium
 * Behavior: Returns the text for a level number from one of two key tables,
 *   chosen by the second argument. With that argument set, the numbers 15, 21
 *   and 22 are replaced by 4, 7 and 3 and the number 23 uses the fixed key
 *   0xCC. Number 24 counts as 11. Returns 0 for number 0 and for numbers above
 *   11.
 * Evidence: func_0F1378 looks up a text by its key, and D_0015B8E8 and
 *   D_0015B918 hold one key for each number. What separates the two tables is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0F0E10, LEVEL_21.REL + 0x0F0E10; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0F0E10 */
extern int D_0015B8E8[];
extern int D_0015B918[];
extern char *func_0F1378(int a);

char *func_0F0E10(unsigned int c, int f)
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
        arg = D_0015B8E8[c];
    else
        arg = D_0015B918[c];
call:
    return func_0F1378(arg);
}

/* RAC5 role
 * Symbol: func_0CA800
 * Name: SelectTargetRecordKeys
 * Kind: inferred
 * Subsystem: Gameplay / Record lookup
 * Confidence: medium
 * Behavior: Clears a pair of record keys, takes the last element of the set
 *   at D_002F8860 and stops if there is none, if its key equals D_001D4120 or
 *   if func_022448 finds no record for it. Otherwise it stores a key pair
 *   chosen by the element's type: a fixed pair, a pair from func_106488 and
 *   the record, or a pair from the record itself, and records in D_001D523C
 *   whether the element was of the first type. If the pair does not resolve to
 *   a record, it clears the selected record pointer D_002F8960.
 * Evidence: func_0CA768 looks the two keys up in a table and sets
 *   D_002F8960, func_0C8DE0 and func_0C8E20 test words of the element, and
 *   func_0D1D60 returns the last 28-byte element. The gameplay meaning of the
 *   fixed keys 0x0B3B7040 and 0x13AF245F is not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0CA800; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0CA800 */
extern int D_001D5234;
extern int D_001D5238;
extern char D_001D523C;
extern int D_001D4120;
extern int D_002F8960;
extern char D_002F8860[];
extern char D_001E51E8[];

extern char *func_0D1D60(char *a0);
extern char *func_022448(int a0, int a1);
extern int func_0C8DE0(char *a0);
extern int func_0C8E20(char *a0);
extern int func_106488(char *a0);
extern int func_0CA768(int a0, int a1);

static __inline__ unsigned char IsPairValid(int kind, int value)
{
    return func_0CA768(kind, value) != 0;
}

void func_0CA800(void)
{
    char *obj;
    char *rec;

    D_001D5234 = 0;
    D_001D5238 = 0;
    obj = func_0D1D60(D_002F8860);
    if (obj == 0) {
        return;
    }
    if (*(int *)(obj + 0x14) == D_001D4120) {
        return;
    }
    rec = func_022448(*(int *)(obj + 0x14), -1);
    if (rec == 0) {
        return;
    }
    if (func_0C8DE0(obj) != 0) {
        D_001D523C = 1;
        if (func_0C8E20(obj) != 0) {
            D_001D5234 = 0x0B3B7040;
            D_001D5238 = 0x13AF245F;
        } else {
            D_001D5234 = func_106488(D_001E51E8);
            D_001D5238 = *(int *)(rec + 0x40);
        }
    } else {
        if (*(int *)(rec + 0x4C) != 0 && *(int *)(rec + 0x48) != 0) {
            D_001D5234 = *(int *)(rec + 0x48);
            D_001D5238 = *(int *)(rec + 0x4C);
        } else {
            D_001D5234 = *(int *)rec;
            D_001D5238 = *(int *)(rec + 4);
        }
        D_001D523C = 0;
    }
    if (!IsPairValid(D_001D5234, D_001D5238)) {
        D_002F8960 = 0;
    }
}

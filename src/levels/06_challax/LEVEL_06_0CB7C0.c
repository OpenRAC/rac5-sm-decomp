/* RAC5 role
 * Symbol: func_0CB7C0
 * Name: SelectTargetRecordKeys
 * Kind: inferred
 * Subsystem: Gameplay / Record lookup
 * Confidence: medium
 * Behavior: Clears a pair of record keys, takes the last element of the set
 *   at D_00319720 and stops if there is none, if its key equals D_001F23A0 or
 *   if func_022D78 finds no record for it. Otherwise it stores a key pair
 *   chosen by the element's type: a fixed pair, a pair from func_105A18 and
 *   the record, or a pair from the record itself, and records in D_001F34BC
 *   whether the element was of the first type. If the pair does not resolve to
 *   a record, it clears the selected record pointer D_00319820.
 * Evidence: func_0CB728 looks the two keys up in a table and sets
 *   D_00319820, func_0C9DA0 and func_0C9DE0 test words of the element, and
 *   func_0D2CF8 returns the last 28-byte element. The gameplay meaning of the
 *   fixed keys 0x0B3B7040 and 0x13AF245F is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0CB7C0; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0CB7C0 */
extern int D_001F34B4;
extern int D_001F34B8;
extern char D_001F34BC;
extern int D_001F23A0;
extern int D_00319820;
extern char D_00319720[];
extern char D_002032E8[];

extern char *func_0D2CF8(char *a0);
extern char *func_022D78(int a0, int a1);
extern int func_0C9DA0(char *a0);
extern int func_0C9DE0(char *a0);
extern int func_105A18(char *a0);
extern int func_0CB728(int a0, int a1);

static __inline__ unsigned char IsPairValid(int kind, int value)
{
    return func_0CB728(kind, value) != 0;
}

void func_0CB7C0(void)
{
    char *obj;
    char *rec;

    D_001F34B4 = 0;
    D_001F34B8 = 0;
    obj = func_0D2CF8(D_00319720);
    if (obj == 0) {
        return;
    }
    if (*(int *)(obj + 0x14) == D_001F23A0) {
        return;
    }
    rec = func_022D78(*(int *)(obj + 0x14), -1);
    if (rec == 0) {
        return;
    }
    if (func_0C9DA0(obj) != 0) {
        D_001F34BC = 1;
        if (func_0C9DE0(obj) != 0) {
            D_001F34B4 = 0x0B3B7040;
            D_001F34B8 = 0x13AF245F;
        } else {
            D_001F34B4 = func_105A18(D_002032E8);
            D_001F34B8 = *(int *)(rec + 0x40);
        }
    } else {
        if (*(int *)(rec + 0x4C) != 0 && *(int *)(rec + 0x48) != 0) {
            D_001F34B4 = *(int *)(rec + 0x48);
            D_001F34B8 = *(int *)(rec + 0x4C);
        } else {
            D_001F34B4 = *(int *)rec;
            D_001F34B8 = *(int *)(rec + 4);
        }
        D_001F34BC = 0;
    }
    if (!IsPairValid(D_001F34B4, D_001F34B8)) {
        D_00319820 = 0;
    }
}

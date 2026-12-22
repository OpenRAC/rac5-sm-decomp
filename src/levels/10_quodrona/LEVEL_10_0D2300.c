/* RAC5 role
 * Symbol: func_0D2300
 * Name: SelectTargetRecordKeys
 * Kind: inferred
 * Subsystem: Gameplay / Record lookup
 * Confidence: medium
 * Behavior: Clears a pair of record keys, takes the last element of the set
 *   at D_00335DA0 and stops if there is none, if its key equals D_0020C4A0 or
 *   if func_023FD8 finds no record for it. Otherwise it stores a key pair
 *   chosen by the element's type: a fixed pair, a pair from func_10D660 and
 *   the record, or a pair from the record itself, and records in D_0020D5BC
 *   whether the element was of the first type. If the pair does not resolve to
 *   a record, it clears the selected record pointer D_00335EA0.
 * Evidence: func_0D2268 looks the two keys up in a table and sets
 *   D_00335EA0, func_0D08E0 and func_0D0920 test words of the element, and
 *   func_0D9838 returns the last 28-byte element. The gameplay meaning of the
 *   fixed keys 0x0B3B7040 and 0x13AF245F is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0D2300; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0D2300 */
extern int D_0020D5B4;
extern int D_0020D5B8;
extern char D_0020D5BC;
extern int D_0020C4A0;
extern int D_00335EA0;
extern char D_00335DA0[];
extern char D_0021D3E8[];

extern char *func_0D9838(char *a0);
extern char *func_023FD8(int a0, int a1);
extern int func_0D08E0(char *a0);
extern int func_0D0920(char *a0);
extern int func_10D660(char *a0);
extern int func_0D2268(int a0, int a1);

static __inline__ unsigned char IsPairValid(int kind, int value)
{
    return func_0D2268(kind, value) != 0;
}

void func_0D2300(void)
{
    char *obj;
    char *rec;

    D_0020D5B4 = 0;
    D_0020D5B8 = 0;
    obj = func_0D9838(D_00335DA0);
    if (obj == 0) {
        return;
    }
    if (*(int *)(obj + 0x14) == D_0020C4A0) {
        return;
    }
    rec = func_023FD8(*(int *)(obj + 0x14), -1);
    if (rec == 0) {
        return;
    }
    if (func_0D08E0(obj) != 0) {
        D_0020D5BC = 1;
        if (func_0D0920(obj) != 0) {
            D_0020D5B4 = 0x0B3B7040;
            D_0020D5B8 = 0x13AF245F;
        } else {
            D_0020D5B4 = func_10D660(D_0021D3E8);
            D_0020D5B8 = *(int *)(rec + 0x40);
        }
    } else {
        if (*(int *)(rec + 0x4C) != 0 && *(int *)(rec + 0x48) != 0) {
            D_0020D5B4 = *(int *)(rec + 0x48);
            D_0020D5B8 = *(int *)(rec + 0x4C);
        } else {
            D_0020D5B4 = *(int *)rec;
            D_0020D5B8 = *(int *)(rec + 4);
        }
        D_0020D5BC = 0;
    }
    if (!IsPairValid(D_0020D5B4, D_0020D5B8)) {
        D_00335EA0 = 0;
    }
}

/* RAC5 role
 * Symbol: func_0C7CF0
 * Name: SelectTargetRecordKeys
 * Kind: inferred
 * Subsystem: Gameplay / Record lookup
 * Confidence: medium
 * Behavior: Clears a pair of record keys, takes the last element of the set
 *   at D_002FDDE0 and stops if there is none, if its key equals D_001D68A0 or
 *   if func_022710 finds no record for it. Otherwise it stores a key pair
 *   chosen by the element's type: a fixed pair, a pair from func_101CB0 and
 *   the record, or a pair from the record itself, and records in D_001D79BC
 *   whether the element was of the first type. If the pair does not resolve to
 *   a record, it clears the selected record pointer D_002FDEE0.
 * Evidence: func_0C7C58 looks the two keys up in a table and sets
 *   D_002FDEE0, func_0C62D0 and func_0C6310 test words of the element, and
 *   func_0CF228 returns the last 28-byte element. The gameplay meaning of the
 *   fixed keys 0x0B3B7040 and 0x13AF245F is not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0C7CF0; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0C7CF0 */
extern int D_001D79B4;
extern int D_001D79B8;
extern char D_001D79BC;
extern int D_001D68A0;
extern int D_002FDEE0;
extern char D_002FDDE0[];
extern char D_001E75E8[];

extern char *func_0CF228(char *a0);
extern char *func_022710(int a0, int a1);
extern int func_0C62D0(char *a0);
extern int func_0C6310(char *a0);
extern int func_101CB0(char *a0);
extern int func_0C7C58(int a0, int a1);

static __inline__ unsigned char IsPairValid(int kind, int value)
{
    return func_0C7C58(kind, value) != 0;
}

void func_0C7CF0(void)
{
    char *obj;
    char *rec;

    D_001D79B4 = 0;
    D_001D79B8 = 0;
    obj = func_0CF228(D_002FDDE0);
    if (obj == 0) {
        return;
    }
    if (*(int *)(obj + 0x14) == D_001D68A0) {
        return;
    }
    rec = func_022710(*(int *)(obj + 0x14), -1);
    if (rec == 0) {
        return;
    }
    if (func_0C62D0(obj) != 0) {
        D_001D79BC = 1;
        if (func_0C6310(obj) != 0) {
            D_001D79B4 = 0x0B3B7040;
            D_001D79B8 = 0x13AF245F;
        } else {
            D_001D79B4 = func_101CB0(D_001E75E8);
            D_001D79B8 = *(int *)(rec + 0x40);
        }
    } else {
        if (*(int *)(rec + 0x4C) != 0 && *(int *)(rec + 0x48) != 0) {
            D_001D79B4 = *(int *)(rec + 0x48);
            D_001D79B8 = *(int *)(rec + 0x4C);
        } else {
            D_001D79B4 = *(int *)rec;
            D_001D79B8 = *(int *)(rec + 4);
        }
        D_001D79BC = 0;
    }
    if (!IsPairValid(D_001D79B4, D_001D79B8)) {
        D_002FDEE0 = 0;
    }
}

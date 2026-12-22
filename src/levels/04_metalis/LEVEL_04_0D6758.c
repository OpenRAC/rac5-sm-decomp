/* RAC5 role
 * Symbol: func_0D6758
 * Name: SelectTargetRecordKeys
 * Kind: inferred
 * Subsystem: Gameplay / Record lookup
 * Confidence: medium
 * Behavior: Clears a pair of record keys, takes the last element of the set
 *   at D_003471A0 and stops if there is none, if its key equals D_0021C960 or
 *   if func_0242F0 finds no record for it. Otherwise it stores a key pair
 *   chosen by the element's type: a fixed pair, a pair from func_11A9B0 and
 *   the record, or a pair from the record itself, and records in D_0021DA7C
 *   whether the element was of the first type. If the pair does not resolve to
 *   a record, it clears the selected record pointer D_003472A0.
 * Evidence: func_0D66C0 looks the two keys up in a table and sets
 *   D_003472A0, func_0D4D38 and func_0D4D78 test words of the element, and
 *   func_0DDCB8 returns the last element. The code is the same as
 *   LEVEL_01:0x0D0EC0. The gameplay meaning of the fixed keys 0x0B3B7040 and
 *   0x13AF245F is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0D6758; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0D6758 */
extern int D_0021DA74;
extern int D_0021DA78;
extern char D_0021DA7C;
extern int D_0021C960;
extern int D_003472A0;
extern char D_003471A0[];
extern char D_0022DDE8[];

extern char *func_0DDCB8(char *a0);
extern char *func_0242F0(int a0, int a1);
extern int func_0D4D38(char *a0);
extern int func_0D4D78(char *a0);
extern int func_11A9B0(char *a0);
extern int func_0D66C0(int a0, int a1);

static __inline__ unsigned char IsPairValid(int kind, int value)
{
    return func_0D66C0(kind, value) != 0;
}

void func_0D6758(void)
{
    char *obj;
    char *rec;

    D_0021DA74 = 0;
    D_0021DA78 = 0;
    obj = func_0DDCB8(D_003471A0);
    if (obj == 0) {
        return;
    }
    if (*(int *)(obj + 0x14) == D_0021C960) {
        return;
    }
    rec = func_0242F0(*(int *)(obj + 0x14), -1);
    if (rec == 0) {
        return;
    }
    if (func_0D4D38(obj) != 0) {
        D_0021DA7C = 1;
        if (func_0D4D78(obj) != 0) {
            D_0021DA74 = 0x0B3B7040;
            D_0021DA78 = 0x13AF245F;
        } else {
            D_0021DA74 = func_11A9B0(D_0022DDE8);
            D_0021DA78 = *(int *)(rec + 0x40);
        }
    } else {
        if (*(int *)(rec + 0x4C) != 0 && *(int *)(rec + 0x48) != 0) {
            D_0021DA74 = *(int *)(rec + 0x48);
            D_0021DA78 = *(int *)(rec + 0x4C);
        } else {
            D_0021DA74 = *(int *)rec;
            D_0021DA78 = *(int *)(rec + 4);
        }
        D_0021DA7C = 0;
    }
    if (!IsPairValid(D_0021DA74, D_0021DA78)) {
        D_003472A0 = 0;
    }
}

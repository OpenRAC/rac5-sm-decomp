/* RAC5 role
 * Symbol: func_0D0CA8
 * Name: SelectTargetRecordKeys
 * Kind: inferred
 * Subsystem: Gameplay / Record lookup
 * Confidence: medium
 * Behavior: Clears a pair of record keys, takes the last element of the set
 *   at D_00347820 and stops if there is none, if its key equals D_0021BB20 or
 *   if func_024540 finds no record for it. Otherwise it stores a key pair
 *   chosen by the element's type: a fixed pair, a pair from func_10D110 and
 *   the record, or a pair from the record itself, and records in D_0021CC3C
 *   whether the element was of the first type. If the pair does not resolve to
 *   a record, it clears the selected record pointer D_00347920.
 * Evidence: func_0D0C10 looks the two keys up in a table and sets
 *   D_00347920, func_0CF288 and func_0CF2C8 test words of the element, and
 *   func_0D81E0 returns the last element. The code is the same as
 *   LEVEL_01:0x0D0EC0. The gameplay meaning of the fixed keys 0x0B3B7040 and
 *   0x13AF245F is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0D0CA8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0D0CA8 */
extern int D_0021CC34;
extern int D_0021CC38;
extern char D_0021CC3C;
extern int D_0021BB20;
extern int D_00347920;
extern char D_00347820[];
extern char D_0022D368[];

extern char *func_0D81E0(char *a0);
extern char *func_024540(int a0, int a1);
extern int func_0CF288(char *a0);
extern int func_0CF2C8(char *a0);
extern int func_10D110(char *a0);
extern int func_0D0C10(int a0, int a1);

static __inline__ unsigned char IsPairValid(int kind, int value)
{
    return func_0D0C10(kind, value) != 0;
}

void func_0D0CA8(void)
{
    char *obj;
    char *rec;

    D_0021CC34 = 0;
    D_0021CC38 = 0;
    obj = func_0D81E0(D_00347820);
    if (obj == 0) {
        return;
    }
    if (*(int *)(obj + 0x14) == D_0021BB20) {
        return;
    }
    rec = func_024540(*(int *)(obj + 0x14), -1);
    if (rec == 0) {
        return;
    }
    if (func_0CF288(obj) != 0) {
        D_0021CC3C = 1;
        if (func_0CF2C8(obj) != 0) {
            D_0021CC34 = 0x0B3B7040;
            D_0021CC38 = 0x13AF245F;
        } else {
            D_0021CC34 = func_10D110(D_0022D368);
            D_0021CC38 = *(int *)(rec + 0x40);
        }
    } else {
        if (*(int *)(rec + 0x4C) != 0 && *(int *)(rec + 0x48) != 0) {
            D_0021CC34 = *(int *)(rec + 0x48);
            D_0021CC38 = *(int *)(rec + 0x4C);
        } else {
            D_0021CC34 = *(int *)rec;
            D_0021CC38 = *(int *)(rec + 4);
        }
        D_0021CC3C = 0;
    }
    if (!IsPairValid(D_0021CC34, D_0021CC38)) {
        D_00347920 = 0;
    }
}

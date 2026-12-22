/* RAC5 role
 * Symbol: func_0BFAF8
 * Name: SelectTargetRecordKeys
 * Kind: inferred
 * Subsystem: Gameplay / Record lookup
 * Confidence: medium
 * Behavior: Clears a pair of record keys, takes the last element of the set
 *   at D_0026BD20 and stops if there is none, if its key equals D_001A4950 or
 *   if func_021A90 finds no record for it. Otherwise it stores a key pair
 *   chosen by the element's type: a fixed pair, a pair from func_0EF670 and
 *   the record, or a pair from the record itself, and records in D_001A5A6C
 *   whether the element was of the first type. If the pair does not resolve to
 *   a record, it clears the selected record pointer D_0026BE20.
 * Evidence: func_0BFA60 looks the two keys up in a table and sets
 *   D_0026BE20, func_0BE0D8 and func_0BE118 test words of the element, and
 *   func_0C7030 returns the last 28-byte element. The gameplay meaning of the
 *   fixed keys 0x0B3B7040 and 0x13AF245F is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0BFAF8; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0BFAF8 */
extern int D_001A5A64;
extern int D_001A5A68;
extern char D_001A5A6C;
extern int D_001A4950;
extern int D_0026BE20;
extern char D_0026BD20[];
extern char D_001BC7A8[];

extern char *func_0C7030(char *a0);
extern char *func_021A90(int a0, int a1);
extern int func_0BE0D8(char *a0);
extern int func_0BE118(char *a0);
extern int func_0EF670(char *a0);
extern int func_0BFA60(int a0, int a1);

static __inline__ unsigned char IsPairValid(int kind, int value)
{
    return func_0BFA60(kind, value) != 0;
}

void func_0BFAF8(void)
{
    char *obj;
    char *rec;

    D_001A5A64 = 0;
    D_001A5A68 = 0;
    obj = func_0C7030(D_0026BD20);
    if (obj == 0) {
        return;
    }
    if (*(int *)(obj + 0x14) == D_001A4950) {
        return;
    }
    rec = func_021A90(*(int *)(obj + 0x14), -1);
    if (rec == 0) {
        return;
    }
    if (func_0BE0D8(obj) != 0) {
        D_001A5A6C = 1;
        if (func_0BE118(obj) != 0) {
            D_001A5A64 = 0x0B3B7040;
            D_001A5A68 = 0x13AF245F;
        } else {
            D_001A5A64 = func_0EF670(D_001BC7A8);
            D_001A5A68 = *(int *)(rec + 0x40);
        }
    } else {
        if (*(int *)(rec + 0x4C) != 0 && *(int *)(rec + 0x48) != 0) {
            D_001A5A64 = *(int *)(rec + 0x48);
            D_001A5A68 = *(int *)(rec + 0x4C);
        } else {
            D_001A5A64 = *(int *)rec;
            D_001A5A68 = *(int *)(rec + 4);
        }
        D_001A5A6C = 0;
    }
    if (!IsPairValid(D_001A5A64, D_001A5A68)) {
        D_0026BE20 = 0;
    }
}

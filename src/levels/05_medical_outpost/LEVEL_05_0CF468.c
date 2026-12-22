/* RAC5 role
 * Symbol: func_0CF468
 * Name: SelectTargetRecordKeys
 * Kind: inferred
 * Subsystem: Gameplay / Record lookup
 * Confidence: medium
 * Behavior: Clears a pair of record keys, takes the last element of the set
 *   at D_00318860 and stops if there is none, if its key equals D_001F2820 or
 *   if func_023608 finds no record for it. Otherwise it stores a key pair
 *   chosen by the element's type: a fixed pair, a pair from func_10B888 and
 *   the record, or a pair from the record itself, and records in D_001F393C
 *   whether the element was of the first type. If the pair does not resolve to
 *   a record, it clears the selected record pointer D_00318960.
 * Evidence: func_0CF3D0 looks the two keys up in a table and sets
 *   D_00318960, func_0CDA48 and func_0CDA88 test words of the element, and
 *   func_0D69A0 returns the last 28-byte element. The gameplay meaning of the
 *   fixed keys 0x0B3B7040 and 0x13AF245F is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0CF468; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0CF468 */
extern int D_001F3934;
extern int D_001F3938;
extern char D_001F393C;
extern int D_001F2820;
extern int D_00318960;
extern char D_00318860[];
extern char D_00203368[];

extern char *func_0D69A0(char *a0);
extern char *func_023608(int a0, int a1);
extern int func_0CDA48(char *a0);
extern int func_0CDA88(char *a0);
extern int func_10B888(char *a0);
extern int func_0CF3D0(int a0, int a1);

static __inline__ unsigned char IsPairValid(int kind, int value)
{
    return func_0CF3D0(kind, value) != 0;
}

void func_0CF468(void)
{
    char *obj;
    char *rec;

    D_001F3934 = 0;
    D_001F3938 = 0;
    obj = func_0D69A0(D_00318860);
    if (obj == 0) {
        return;
    }
    if (*(int *)(obj + 0x14) == D_001F2820) {
        return;
    }
    rec = func_023608(*(int *)(obj + 0x14), -1);
    if (rec == 0) {
        return;
    }
    if (func_0CDA48(obj) != 0) {
        D_001F393C = 1;
        if (func_0CDA88(obj) != 0) {
            D_001F3934 = 0x0B3B7040;
            D_001F3938 = 0x13AF245F;
        } else {
            D_001F3934 = func_10B888(D_00203368);
            D_001F3938 = *(int *)(rec + 0x40);
        }
    } else {
        if (*(int *)(rec + 0x4C) != 0 && *(int *)(rec + 0x48) != 0) {
            D_001F3934 = *(int *)(rec + 0x48);
            D_001F3938 = *(int *)(rec + 0x4C);
        } else {
            D_001F3934 = *(int *)rec;
            D_001F3938 = *(int *)(rec + 4);
        }
        D_001F393C = 0;
    }
    if (!IsPairValid(D_001F3934, D_001F3938)) {
        D_00318960 = 0;
    }
}

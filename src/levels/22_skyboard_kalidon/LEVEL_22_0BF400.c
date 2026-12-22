/* RAC5 role
 * Symbol: func_0BF400
 * Name: SelectTargetRecordKeys
 * Kind: inferred
 * Subsystem: Gameplay / Record lookup
 * Confidence: medium
 * Behavior: Clears a pair of record keys, takes the last element of the set
 *   at D_00282560 and stops if there is none, if its key equals D_00162820 or
 *   if func_01F4A8 finds no record for it. Otherwise it stores a key pair
 *   chosen by the element's type: a fixed pair, a pair from func_0EB1F0 and
 *   the record, or a pair from the record itself, and records in D_0016393C
 *   whether the element was of the first type. If the pair does not resolve to
 *   a record, it clears the selected record pointer D_00282660.
 * Evidence: func_0BF368 looks the two keys up in a table and sets
 *   D_00282660, func_0BD9E0 and func_0BDA20 test words of the element, and
 *   func_0C6938 returns the last 28-byte element. The gameplay meaning of the
 *   fixed keys 0x0B3B7040 and 0x13AF245F is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0BF400; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0BF400 */
extern int D_00163934;
extern int D_00163938;
extern char D_0016393C;
extern int D_00162820;
extern int D_00282660;
extern char D_00282560[];
extern char D_001718E8[];

extern char *func_0C6938(char *a0);
extern char *func_01F4A8(int a0, int a1);
extern int func_0BD9E0(char *a0);
extern int func_0BDA20(char *a0);
extern int func_0EB1F0(char *a0);
extern int func_0BF368(int a0, int a1);

static __inline__ unsigned char IsPairValid(int kind, int value)
{
    return func_0BF368(kind, value) != 0;
}

void func_0BF400(void)
{
    char *obj;
    char *rec;

    D_00163934 = 0;
    D_00163938 = 0;
    obj = func_0C6938(D_00282560);
    if (obj == 0) {
        return;
    }
    if (*(int *)(obj + 0x14) == D_00162820) {
        return;
    }
    rec = func_01F4A8(*(int *)(obj + 0x14), -1);
    if (rec == 0) {
        return;
    }
    if (func_0BD9E0(obj) != 0) {
        D_0016393C = 1;
        if (func_0BDA20(obj) != 0) {
            D_00163934 = 0x0B3B7040;
            D_00163938 = 0x13AF245F;
        } else {
            D_00163934 = func_0EB1F0(D_001718E8);
            D_00163938 = *(int *)(rec + 0x40);
        }
    } else {
        if (*(int *)(rec + 0x4C) != 0 && *(int *)(rec + 0x48) != 0) {
            D_00163934 = *(int *)(rec + 0x48);
            D_00163938 = *(int *)(rec + 0x4C);
        } else {
            D_00163934 = *(int *)rec;
            D_00163938 = *(int *)(rec + 4);
        }
        D_0016393C = 0;
    }
    if (!IsPairValid(D_00163934, D_00163938)) {
        D_00282660 = 0;
    }
}

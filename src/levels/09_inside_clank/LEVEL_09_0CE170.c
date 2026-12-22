/* RAC5 role
 * Symbol: func_0CE170
 * Name: SelectTargetRecordKeys
 * Kind: inferred
 * Subsystem: Gameplay / Record lookup
 * Confidence: medium
 * Behavior: Clears a pair of record keys, takes the last element of the set
 *   at D_00314120 and stops if there is none, if its key equals D_001ED2A0 or
 *   if func_023968 finds no record for it. Otherwise it stores a key pair
 *   chosen by the element's type: a fixed pair, a pair from func_108838 and
 *   the record, or a pair from the record itself, and records in D_001EE3BC
 *   whether the element was of the first type. If the pair does not resolve to
 *   a record, it clears the selected record pointer D_00314220.
 * Evidence: func_0CE0D8 looks the two keys up in a table and sets
 *   D_00314220, func_0CC750 and func_0CC790 test words of the element, and
 *   func_0D56A8 returns the last 28-byte element. The gameplay meaning of the
 *   fixed keys 0x0B3B7040 and 0x13AF245F is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0CE170; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0CE170 */
extern int D_001EE3B4;
extern int D_001EE3B8;
extern char D_001EE3BC;
extern int D_001ED2A0;
extern int D_00314220;
extern char D_00314120[];
extern char D_001FE068[];

extern char *func_0D56A8(char *a0);
extern char *func_023968(int a0, int a1);
extern int func_0CC750(char *a0);
extern int func_0CC790(char *a0);
extern int func_108838(char *a0);
extern int func_0CE0D8(int a0, int a1);

static __inline__ unsigned char IsPairValid(int kind, int value)
{
    return func_0CE0D8(kind, value) != 0;
}

void func_0CE170(void)
{
    char *obj;
    char *rec;

    D_001EE3B4 = 0;
    D_001EE3B8 = 0;
    obj = func_0D56A8(D_00314120);
    if (obj == 0) {
        return;
    }
    if (*(int *)(obj + 0x14) == D_001ED2A0) {
        return;
    }
    rec = func_023968(*(int *)(obj + 0x14), -1);
    if (rec == 0) {
        return;
    }
    if (func_0CC750(obj) != 0) {
        D_001EE3BC = 1;
        if (func_0CC790(obj) != 0) {
            D_001EE3B4 = 0x0B3B7040;
            D_001EE3B8 = 0x13AF245F;
        } else {
            D_001EE3B4 = func_108838(D_001FE068);
            D_001EE3B8 = *(int *)(rec + 0x40);
        }
    } else {
        if (*(int *)(rec + 0x4C) != 0 && *(int *)(rec + 0x48) != 0) {
            D_001EE3B4 = *(int *)(rec + 0x48);
            D_001EE3B8 = *(int *)(rec + 0x4C);
        } else {
            D_001EE3B4 = *(int *)rec;
            D_001EE3B8 = *(int *)(rec + 4);
        }
        D_001EE3BC = 0;
    }
    if (!IsPairValid(D_001EE3B4, D_001EE3B8)) {
        D_00314220 = 0;
    }
}

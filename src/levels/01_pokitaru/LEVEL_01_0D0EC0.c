/* RAC5 role
 * Symbol: func_0D0EC0
 * Name: SelectTargetRecordKeys
 * Kind: inferred
 * Subsystem: Gameplay / Record lookup
 * Confidence: medium
 * Behavior: Clears a pair of record keys, takes the last element of the set
 *   at D_0032C9A0 and stops if there is none, if its key equals D_002034A0 or
 *   if func_024670 finds no record for it. Otherwise it stores a key pair
 *   chosen by the element's type: a fixed pair, a pair from func_10F448 and
 *   the record, or a pair from the record itself, and records in D_002045BC
 *   whether the element was of the first type. If the pair does not resolve to
 *   a record, it clears the selected record pointer D_0032CAA0.
 * Evidence: func_0D0E28 looks the two keys up in a table and sets
 *   D_0032CAA0, func_0CF4A0 and func_0CF4E0 test words of the element, and
 *   func_0D83F8 returns the last 28-byte element. The gameplay meaning of the
 *   fixed keys 0x0B3B7040 and 0x13AF245F is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0D0EC0; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0D0EC0 */
extern int D_002045B4;
extern int D_002045B8;
extern char D_002045BC;
extern int D_002034A0;
extern int D_0032CAA0;
extern char D_0032C9A0[];
extern char D_00214468[];

extern char *func_0D83F8(char *a0);
extern char *func_024670(int a0, int a1);
extern int func_0CF4A0(char *a0);
extern int func_0CF4E0(char *a0);
extern int func_10F448(char *a0);
extern int func_0D0E28(int a0, int a1);

static __inline__ unsigned char IsPairValid(int kind, int value)
{
    return func_0D0E28(kind, value) != 0;
}

void func_0D0EC0(void)
{
    char *obj;
    char *rec;

    D_002045B4 = 0;
    D_002045B8 = 0;
    obj = func_0D83F8(D_0032C9A0);
    if (obj == 0) {
        return;
    }
    if (*(int *)(obj + 0x14) == D_002034A0) {
        return;
    }
    rec = func_024670(*(int *)(obj + 0x14), -1);
    if (rec == 0) {
        return;
    }
    if (func_0CF4A0(obj) != 0) {
        D_002045BC = 1;
        if (func_0CF4E0(obj) != 0) {
            D_002045B4 = 0x0B3B7040;
            D_002045B8 = 0x13AF245F;
        } else {
            D_002045B4 = func_10F448(D_00214468);
            D_002045B8 = *(int *)(rec + 0x40);
        }
    } else {
        if (*(int *)(rec + 0x4C) != 0 && *(int *)(rec + 0x48) != 0) {
            D_002045B4 = *(int *)(rec + 0x48);
            D_002045B8 = *(int *)(rec + 0x4C);
        } else {
            D_002045B4 = *(int *)rec;
            D_002045B8 = *(int *)(rec + 4);
        }
        D_002045BC = 0;
    }
    if (!IsPairValid(D_002045B4, D_002045B8)) {
        D_0032CAA0 = 0;
    }
}

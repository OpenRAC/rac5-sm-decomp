/* RAC5 role
 * Symbol: func_000378
 * Name: EvaluateTableEntryConditions
 * Kind: inferred
 * Subsystem: Table entry / Conditions
 * Confidence: medium
 * Behavior: Refreshes the indexed entry. When func_0002D8 returns zero for
 *   the entry's first id, returns the result of its first condition combined
 *   with the second one when the second id is below 6. Otherwise returns 0,
 *   optionally submits a fixed message id, and plays the entry's cue when
 *   func_000650 passes.
 * Evidence: func_000580 checks each condition. The flag argument guards
 *   every func_0B3C38 call. func_0008F8 plays or updates a sound cue. The menu
 *   or system that owns this table is not confirmed.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x000378; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x000378 */
typedef struct Entry {
    int pad_00;
    int a;
    int b;
    int c;
    int pad_10;
} Entry;

extern Entry D_0020B500[];
extern char D_0020B4E8[];
extern char D_00235140[];

extern void func_000300(int idx);
extern unsigned int func_0002D8(int index);
extern int func_000580(int a0, int a1, int a2, int a3);
extern int func_000358(int index);
extern int func_000650(char *a0);
extern int func_038A38(char *a);
extern int func_0B3C68(int a);
extern void func_0B3C38(int a, int b, unsigned int c);
extern void func_0008F8(unsigned int id, int flag);

int func_000378(int idx, int x, int flag)
{
    Entry *e;
    int ok;
    int h;
    int t;

    func_000300(idx);
    e = &D_0020B500[idx];
    if (func_0002D8(e->a) == 0) {
        ok = func_000580(e->c, e->a, x, flag);
        if (e->b < 6) {
            t = func_000580(e->c, e->b, x, flag) != 0;
            ok = ok ? t : 0;
        }
        return ok;
    }
    h = func_000358(idx);
    if (func_000650((char *)h)) {
        if (flag) {
            if (!(func_038A38(D_00235140) & 0xFF)) {
                func_0B3C68(-0x9E);
                func_0B3C38(0, -0x9E, -1);
            }
        }
        func_0008F8(h, 0);
        return 0;
    }
    if (flag) {
        if (!(func_038A38(D_00235140) & 0xFF)) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                func_0B3C38((int)D_0020B4E8, -0x37, -1);
            } while (0);
        }
    }
    return 0;
}

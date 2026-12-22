/* RAC5 role
 * Symbol: func_16BD98
 * Name: AddGroupMember
 * Kind: inferred
 * Subsystem: Enemies / Group positions
 * Confidence: medium
 * Behavior: Activates one slot of a group manager for an owner. Releases the
 *   slot first when it is active, stores the owner and the active flag, and
 *   raises the member count of the owner. When the count is above the limit at
 *   0x109 of the manager, it sets flag 2 of the slot and assigns places to the
 *   group with func_16E5B0.
 * Evidence: func_16BF78 clears the active flag of a slot and lowers the same
 *   count, and func_16E5B0 places the members of one owner around a point. The
 *   names of the two counters are not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16BD98; one complete USA placement
 */

/* LEVEL_02.REL:0x16BD98 */
typedef struct {
    char pad0[0x18];
    unsigned char flags;
    char pad19;
    unsigned char b1A;
    unsigned char b1B;
} Entry;

typedef struct {
    Entry entries[1];
} Table;

typedef struct {
    char pad0[0x54];
    Entry *p54;
} Obj;

extern void func_16BF78(Obj *o, unsigned char idx);
extern void func_16E5B0(char *manager, int owner);

void func_16BD98(Obj *o, unsigned char i, int j)
{
    Entry *base;
    Entry *e;
    unsigned char *cnt;
    unsigned char *c;

    base = o->p54;
    e = base + i;
    if (e->flags & 1) {
        func_16BF78(o, i);
    }
    e->b1B = (unsigned char)j;
    e->flags = e->flags | 1;
    cnt = (unsigned char *)base + 0x10A;
    c = cnt + j;
    *c = *c + 1;
    if (!(((unsigned char *)base)[0x109] < *c)) {
        e->b1A = 0;
        e->flags = e->flags | 2;
        func_16E5B0((char *)base, j);
    }
}

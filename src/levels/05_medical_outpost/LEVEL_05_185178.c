/* RAC5 role
 * Symbol: func_185178
 * Name: Lvl05MiniBossActivate
 * Kind: descriptive
 * Subsystem: Enemies / Activation
 * Confidence: high
 * Behavior: Activation callback of the level 5 mini boss. It clears the
 *   0x4C-byte state record, stores a mode flag from two saved switches and
 *   returns -1 when the first switch reads exactly 1 while the mode is off. It
 *   then turns three stored link offsets into pointers and returns 0 if one
 *   cannot be resolved. On success it installs func_1871A8 in the object's
 *   table, sets flag bits on the object and the linked object, clears two
 *   state fields and returns 1.
 * Evidence: The level's class table lists this function as the activate slot
 *   of Lvl05MiniBoss. The offsets are added to the global base D_001F5E14, as
 *   in other accepted activation callbacks. The meaning of the switch index
 *   0x72 is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x185178; one complete USA placement
 */

/* LEVEL_05.REL:0x185178 */
typedef struct {
    char pad00[0x64];
    unsigned int flags;
} Peer;

typedef struct {
    unsigned int w0;
    unsigned int w4;
    Peer *peer;
} Link;

typedef struct {
    char pad00[0x3C];
    int w3C;
    char pad40[0x08];
    unsigned char b48;
    unsigned char b49;
} Sub;

typedef struct {
    char pad00[0xDC];
    void *fn;
} Vt;

typedef struct {
    char pad00[0x48];
    Vt *vt;
    char pad4C[0x08];
    Link *link;
    Sub *sub;
    char pad5C[0x08];
    unsigned int flags;
} Obj;

extern unsigned char *D_001F5E14;
extern void *memset(void *p, int v, unsigned int n);
extern unsigned int func_0261F0(int index, unsigned int bit);
extern unsigned char func_0263C0(unsigned int index);
extern void func_1871A8(void *object);

static __inline__ int Reloc(unsigned int *slot)
{
    if (*slot == 0) {
        return 0;
    }
    *slot = (unsigned int)(D_001F5E14 + *slot);
    return 1;
}

static __inline__ int Rebase(unsigned int *slot)
{
    unsigned char *p;

    if (*slot == 0) {
        return 0;
    }
    p = D_001F5E14 + *slot;
    if (*(unsigned int *)(p + 0x40) == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (unsigned int)p;
    return 1;
}

int func_185178(Obj *o)
{
    Link *link;
    Sub *sub;

    sub = o->sub;
    link = o->link;
    memset(sub, 0, 0x4C);
    if (func_0261F0(0x72, 0) != 0 && func_0263C0(6) == 0) {
        sub->b49 = 1;
    } else {
        sub->b49 = 0;
        if (func_0261F0(0x72, 0) == 1) {
            return -1;
        }
    }
    if (!Reloc(&link->w0)) {
        return 0;
    }
    if (!Rebase(&link->w4)) {
        return 0;
    }
    if (!Rebase((unsigned int *)&link->peer)) {
        return 0;
    }
    o->vt->fn = func_1871A8;
    o->flags |= 0x20;
    link->peer->flags |= 0x20;
    link->peer->flags |= 0x10;
    sub->w3C = 0;
    sub->b48 = 0;
    return 1;
}

/* RAC5 role
 * Symbol: func_0A14C8
 * Name: QueueMatrixDisplayListPacket
 * Kind: descriptive
 * Subsystem: Graphics / Display list
 * Confidence: high
 * Behavior: Looks up a hardware address for a matrix slot and returns when
 *   it is negative. Otherwise it closes the current display-list packet with a
 *   one-quadword block whose last word is 0x13000000, then opens a second
 *   packet with a header that combines the address with 0x6C040000 and copies
 *   the 64-byte source block after it. The list cursors are advanced past both
 *   packets.
 * Evidence: The tag g_cntTag and the current list inside db_dlist (at 0x54)
 *   are the named display-list objects used by the other graphics-library
 *   bodies, and the slot address comes from the table D_0020EEC8. 0x6C040000
 *   has the form of an unpack command for four quadwords; the contents of the
 *   slot table are not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0A14C8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0A14C8 */
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

struct Pk16 {
    char b[16];
};

struct Block {
    u128 q0;
    u128 q1;
    u128 q2;
    u128 q3;
};

struct Ctx {
    int pad_00;
    unsigned int *p_04;
    struct Pk16 *p_08;
};

extern int D_0020EEC8[];
extern char db_dlist[];
extern struct Pk16 g_cntTag[];

void func_0A14C8(int slot, struct Block *src)
{
    struct Ctx *c;
    struct Ctx *d;
    unsigned int *w;
    int id;
    char *dl;

    dl = db_dlist;
    id = D_0020EEC8[slot];
    if (id >= 0) {
        c = *(struct Ctx **)(dl + 0x54);
        *c->p_08 = g_cntTag[0];
        w = c->p_04;
        w[0] = 0;
        w[1] = 0;
        w[2] = 0;
        w[3] = 0x13000000;
        c->p_04 = (unsigned int *)((char *)c->p_04 + 0x10);
        *(unsigned short *)c->p_08 = 1;
        c->p_08 = (struct Pk16 *)c->p_04;
        c->p_04 = (unsigned int *)((char *)c->p_04 + 0x10);
        d = *(struct Ctx **)(dl + 0x54);
        *d->p_08 = g_cntTag[0];
        *(u128 *)d->p_04 = 0;
        ((unsigned int *)d->p_04)[3] = id | 0x6C040000;
        ((struct Block *)((char *)d->p_04 + 0x10))->q0 = src->q0;
        ((struct Block *)((char *)d->p_04 + 0x10))->q1 = src->q1;
        ((struct Block *)((char *)d->p_04 + 0x10))->q2 = src->q2;
        ((struct Block *)((char *)d->p_04 + 0x10))->q3 = src->q3;
        *(unsigned short *)d->p_08 = 5;
        d->p_08 = (struct Pk16 *)((char *)d->p_04 + 0x50);
        d->p_04 = (unsigned int *)((char *)d->p_04 + 0x60);
    }
}

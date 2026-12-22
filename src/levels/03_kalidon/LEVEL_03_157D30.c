/* RAC5 role
 * Symbol: func_157D30
 * Name: ClaimObjectSlot
 * Kind: descriptive
 * Subsystem: Objects / Slot owner
 * Confidence: high
 * Behavior: Stores an object and a value in the first free of the twelve
 *   slots of an owner, clears a flag byte of the slot, raises the slot count
 *   and sets flag 0x20 of the object. Returns the slot index, or 0xFF when all
 *   slots are taken.
 * Evidence: The slots are arrays at 0x20, 0x50, 0x88 and 0x94 of the record
 *   at 0x54 of the owner, and the count is the byte at 0xA4. Two activation
 *   functions claim a slot for the object they start and use the returned
 *   index. What the owner stands for is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x157D30; one complete USA placement
 */

/* LEVEL_03.REL:0x157D30 */
typedef struct X { char pad00[0x64]; unsigned int w64; } X;
typedef struct St { char pad00[0x20]; X *x[12]; int w[14]; unsigned char used[12]; unsigned char b94[12]; char pad_a0[4]; unsigned char cnt; } St;
typedef struct Obj { char pad00[0x54]; St *f54; } Obj;
int func_157D30(Obj *o, X *x, int w)
{
    St *st = o->f54;
    unsigned int i;
    if (st->cnt >= 12) return 0xFF;
    for (i = 0; i < 12; i++) {
        if (st->used[i] == 0) {
            st->x[i] = x;
            st->used[i] = 1;
            st->b94[i] = 0;
            st->w[i] = w;
            x->w64 |= 0x20;
            st->cnt++;
            return i & 0xFF;
        }
    }
    return 0xFF;
}

/* RAC5 role
 * Symbol: func_01DCC0
 * Name: RefreshItemAvailabilityFlags
 * Kind: inferred
 * Subsystem: Weapons / Item upgrades
 * Confidence: medium
 * Behavior: Rewrites up to six flag bits of an item record from the ammo and
 *   level state of a gadget. Mode 2 uses one availability query for bits 1 and
 *   2 and sets bit 3. Mode 5 clears bit 1 when either an availability query or
 *   the level is not 0. Other modes set bits 0 and 1 from whether the level is
 *   at least 3, and bits 2 to 5 from the availability of the two slots
 *   combined with that test; the bits of a slot stay unchanged when the slot
 *   does not match.
 * Evidence: func_01F000 and func_01EE70 search the gadget records of an
 *   owner, func_01EF80 returns the entry of a slot, func_01F208 tests the
 *   level against 2 and func_01F5E8 reads a level value. The caller
 *   LEVEL_01:0x02C198 passes a level value minus one. What the single bits
 *   select on screen is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x01DCC0, LEVEL_21.REL + 0x01DCC0; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x01DCC0 */
extern unsigned char func_01F000(int first, int second, int third);
extern int func_01F5E8(int mode, int field);
extern unsigned char func_01F208(int mode, int item);
extern unsigned int func_01EF80(unsigned int owner, int slot);
extern int func_01EE70(int mode, int slot, unsigned int index, int item);

static __inline__ void Mark(unsigned short *flags, unsigned short mask, unsigned char off)
{
    if (off)
        *flags &= ~mask;
    else
        *flags |= mask;
}

static __inline__ unsigned char Not(unsigned char value)
{
    return value ^ 1;
}

static __inline__ unsigned char Both(unsigned char a, unsigned char b)
{
    return a & b;
}

void func_01DCC0(unsigned short *flags, int mode, int item, int tier)
{
    if (mode == 2) {
        unsigned char on = func_01F000(2, 1, item);

        Mark(flags, 2, Not(on));
        Mark(flags, 4, on);
        Mark(flags, 8, 0);
    } else if (mode == 5) {
        unsigned char on = func_01F000(5, 0xB, -1);
        int level = tier == -1 ? func_01F5E8(5, -1) : tier;

        Mark(flags, 2, on || level);
    } else {
        unsigned char big = tier != -1 ? tier >= 3 : func_01F208(mode, item);
        int slot;

        Mark(flags, 1, Not(big));
        Mark(flags, 2, big);
        slot = func_01EF80(mode, 0);
        if (func_01EE70(mode, slot, 0, item)) {
            unsigned char on = func_01F000(mode, slot, item);

            Mark(flags, 4, Both(on != 0, Not(big)));
            Mark(flags, 8, Both(big != 0, on != 0));
        }
        slot = func_01EF80(mode, 1);
        if (func_01EE70(mode, slot, 1, item)) {
            unsigned char on = func_01F000(mode, slot, item);

            Mark(flags, 0x10, Both(on != 0, Not(big)));
            Mark(flags, 0x20, Both(big != 0, on != 0));
        }
    }
}

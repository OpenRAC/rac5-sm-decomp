/* RAC5 role
 * Symbol: func_197660
 * Name: ReleaseBotsOfNearbyBridges
 * Kind: descriptive
 * Subsystem: Enemies / Survival bot
 * Confidence: medium
 * Behavior: Looks for survival bridges within the given radius of a point.
 *   The actor that is linked to each bridge found gets a flag cleared and is
 *   passed to func_1922A8, which starts a sound and calls the bot.
 * Evidence: func_01A9D8 collects the objects near a point, the key
 *   0xF3066045 is that of the class SurvivalBridge in the class callback
 *   table, and func_196738 returns the linked actor of an object.
 *   LEVEL_04:0x1C8940 calls it with the place of a joint and the radius 0.02.
 *   The meaning of the flag is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x197660; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x197660 */
typedef struct { char pad0[0x20]; int id; } Ent;
typedef struct { char pad0[4]; char *ents; } Tab;
typedef struct { char pad0[0x40]; Tab *tab; unsigned char idx; } Obj;
typedef struct { char pad0[0x64]; int flags; } Lnk;
extern unsigned func_01A9D8(Obj **buf, int cnt, float *position, int b, int c, int d, int e, float radius);
extern int func_196738(Obj *o);
extern void func_1922A8(Lnk *l);

void func_197660(float *position, float radius)
{
    Obj *buf[0x20];
    unsigned n;
    unsigned i;
    Obj *o;
    Lnk *l;

    n = func_01A9D8(buf, 0x20, position, 0x89, 0x81, 0x10, 0, radius);
    if (n == 0)
        return;
    for (i = 0; i < n; i++) {
        o = buf[i];
        if (((Ent *)(o->tab->ents + o->idx * 0x34))->id == (int)0xF3066045) {
            l = (Lnk *)func_196738(o);
            if (l) {
                l->flags &= ~0x10;
                func_1922A8(l);
            }
        }
    }
}

/* RAC5 role
 * Symbol: func_0F4FB0
 * Name: StepSkinPreviewBack
 * Kind: descriptive
 * Subsystem: Multiplayer menu / Skin preview
 * Confidence: medium
 * Behavior: Steps the selected skin of one player back by one with
 *   wrap-around, rotates that player's ring of five preview slots backward and
 *   loads the newly exposed slot. It then places the five slots at even
 *   spacing around zero with a neutral tint, starts the sliding offset at the
 *   negative step and gives the center slot full white.
 * Evidence: D_0011EFA8 is reduced modulo the count D_00117344 and D_0011EFA0
 *   modulo five, and func_0F4BE8 fills a slot of D_00205580 from an index two
 *   places further back. That the entries are player skins rests on the name
 *   of the related preview initializer; the use of D_0011EFB0 by the drawing
 *   code was not traced.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0F4FB0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0F4FB0 */
struct Slot {
    char pad0[0x8C];
    float f8C;
    char pad90[0x10];
    unsigned int iA0;
    char padA4[0x5C];
};

extern unsigned int D_00117344;
extern unsigned int D_0011EFA0[];
extern unsigned int D_0011EFA8[];
extern float D_0011EFB0[];
extern float D_0011F040;
extern struct Slot D_00205580[][5];
extern void func_0F4BE8(struct Slot *s, unsigned int n);

void func_0F4FB0(unsigned int k)
{
    int i;
    unsigned int base;
    struct Slot *cur;
    struct Slot *p;

    D_0011EFA8[k] = (D_0011EFA8[k] + D_00117344 - 1) % D_00117344;
    D_0011EFA0[k] = (D_0011EFA0[k] + 4) % 5;
    cur = &D_00205580[k][D_0011EFA0[k]];
    func_0F4BE8(cur, (D_0011EFA8[k] + D_00117344 - 2) % D_00117344);
    for (i = 0; i < 5; i++) {
        base = (unsigned int)D_00205580;
        p = (struct Slot *)((i + D_0011EFA0[k]) % 5 * sizeof(struct Slot) + k * sizeof(D_00205580[0]) + base);
        p->f8C = (float)(i - 2) * 0.800000011920929f + 0.0f;
        p->iA0 = 0x80808080;
    }
    cur = (struct Slot *)((D_0011EFA0[k] + 2) % 5 * sizeof(struct Slot) + k * sizeof(D_00205580[0]) + (unsigned int)D_00205580);
    D_0011EFB0[k] = -D_0011F040;
    cur->iA0 = 0xFFFFFFFF;
}

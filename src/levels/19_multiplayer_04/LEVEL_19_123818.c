/* RAC5 role
 * Symbol: func_123818
 * Name: StepSkinPreviewBack
 * Kind: descriptive
 * Subsystem: Multiplayer menu / Skin preview
 * Confidence: medium
 * Behavior: Steps the selected skin of one player back by one with
 *   wrap-around, rotates that player's ring of five preview slots backward and
 *   loads the newly exposed slot. It then places the five slots at even
 *   spacing around zero with a neutral tint, starts the sliding offset at the
 *   negative step and gives the center slot full white.
 * Evidence: D_001BDA80 is reduced modulo the count D_001B5E04 and D_001BDA78
 *   modulo five, and func_123450 fills a slot of D_002E21C0 from an index two
 *   places further back. That the entries are player skins rests on the name
 *   of the related preview initializer; the use of D_001BDA88 by the drawing
 *   code was not traced.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x123818; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x123818 */
struct Slot {
    char pad0[0x8C];
    float f8C;
    char pad90[0x10];
    unsigned int iA0;
    char padA4[0x5C];
};

extern unsigned int D_001B5E04;
extern unsigned int D_001BDA78[];
extern unsigned int D_001BDA80[];
extern float D_001BDA88[];
extern float D_001BDB18;
extern struct Slot D_002E21C0[][5];
extern void func_123450(struct Slot *s, unsigned int n);

void func_123818(unsigned int k)
{
    int i;
    unsigned int base;
    struct Slot *cur;
    struct Slot *p;

    D_001BDA80[k] = (D_001BDA80[k] + D_001B5E04 - 1) % D_001B5E04;
    D_001BDA78[k] = (D_001BDA78[k] + 4) % 5;
    cur = &D_002E21C0[k][D_001BDA78[k]];
    func_123450(cur, (D_001BDA80[k] + D_001B5E04 - 2) % D_001B5E04);
    for (i = 0; i < 5; i++) {
        base = (unsigned int)D_002E21C0;
        p = (struct Slot *)((i + D_001BDA78[k]) % 5 * sizeof(struct Slot) + k * sizeof(D_002E21C0[0]) + base);
        p->f8C = (float)(i - 2) * 0.800000011920929f + 0.0f;
        p->iA0 = 0x80808080;
    }
    cur = (struct Slot *)((D_001BDA78[k] + 2) % 5 * sizeof(struct Slot) + k * sizeof(D_002E21C0[0]) + (unsigned int)D_002E21C0);
    D_001BDA88[k] = -D_001BDB18;
    cur->iA0 = 0xFFFFFFFF;
}

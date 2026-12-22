/* RAC5 role
 * Symbol: func_122EB0
 * Name: StepSkinPreviewBack
 * Kind: descriptive
 * Subsystem: Multiplayer menu / Skin preview
 * Confidence: medium
 * Behavior: Steps the selected skin of one player back by one with
 *   wrap-around, rotates that player's ring of five preview slots backward and
 *   loads the newly exposed slot. It then places the five slots at even
 *   spacing around zero with a neutral tint, starts the sliding offset at the
 *   negative step and gives the center slot full white.
 * Evidence: D_001BC908 is reduced modulo the count D_001B4C84 and D_001BC900
 *   modulo five, and func_122AE8 fills a slot of D_002E2040 from an index two
 *   places further back. That the entries are player skins rests on the name
 *   of the related preview initializer; the use of D_001BC910 by the drawing
 *   code was not traced.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x122EB0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x122EB0 */
struct Slot {
    char pad0[0x8C];
    float f8C;
    char pad90[0x10];
    unsigned int iA0;
    char padA4[0x5C];
};

extern unsigned int D_001B4C84;
extern unsigned int D_001BC900[];
extern unsigned int D_001BC908[];
extern float D_001BC910[];
extern float D_001BC9A0;
extern struct Slot D_002E2040[][5];
extern void func_122AE8(struct Slot *s, unsigned int n);

void func_122EB0(unsigned int k)
{
    int i;
    unsigned int base;
    struct Slot *cur;
    struct Slot *p;

    D_001BC908[k] = (D_001BC908[k] + D_001B4C84 - 1) % D_001B4C84;
    D_001BC900[k] = (D_001BC900[k] + 4) % 5;
    cur = &D_002E2040[k][D_001BC900[k]];
    func_122AE8(cur, (D_001BC908[k] + D_001B4C84 - 2) % D_001B4C84);
    for (i = 0; i < 5; i++) {
        base = (unsigned int)D_002E2040;
        p = (struct Slot *)((i + D_001BC900[k]) % 5 * sizeof(struct Slot) + k * sizeof(D_002E2040[0]) + base);
        p->f8C = (float)(i - 2) * 0.800000011920929f + 0.0f;
        p->iA0 = 0x80808080;
    }
    cur = (struct Slot *)((D_001BC900[k] + 2) % 5 * sizeof(struct Slot) + k * sizeof(D_002E2040[0]) + (unsigned int)D_002E2040);
    D_001BC910[k] = -D_001BC9A0;
    cur->iA0 = 0xFFFFFFFF;
}

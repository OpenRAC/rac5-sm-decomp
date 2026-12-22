/* RAC5 role
 * Symbol: func_1228D8
 * Name: StepSkinPreviewBack
 * Kind: descriptive
 * Subsystem: Multiplayer menu / Skin preview
 * Confidence: medium
 * Behavior: Steps the selected skin of one player back by one with
 *   wrap-around, rotates that player's ring of five preview slots backward and
 *   loads the newly exposed slot. It then places the five slots at even
 *   spacing around zero with a neutral tint, starts the sliding offset at the
 *   negative step and gives the center slot full white.
 * Evidence: D_001AFF00 is reduced modulo the count D_001A8284 and D_001AFEF8
 *   modulo five, and func_122510 fills a slot of D_002D3340 from an index two
 *   places further back. That the entries are player skins rests on the name
 *   of the related preview initializer; the use of D_001AFF08 by the drawing
 *   code was not traced.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1228D8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1228D8 */
struct Slot {
    char pad0[0x8C];
    float f8C;
    char pad90[0x10];
    unsigned int iA0;
    char padA4[0x5C];
};

extern unsigned int D_001A8284;
extern unsigned int D_001AFEF8[];
extern unsigned int D_001AFF00[];
extern float D_001AFF08[];
extern float D_001AFF98;
extern struct Slot D_002D3340[][5];
extern void func_122510(struct Slot *s, unsigned int n);

void func_1228D8(unsigned int k)
{
    int i;
    unsigned int base;
    struct Slot *cur;
    struct Slot *p;

    D_001AFF00[k] = (D_001AFF00[k] + D_001A8284 - 1) % D_001A8284;
    D_001AFEF8[k] = (D_001AFEF8[k] + 4) % 5;
    cur = &D_002D3340[k][D_001AFEF8[k]];
    func_122510(cur, (D_001AFF00[k] + D_001A8284 - 2) % D_001A8284);
    for (i = 0; i < 5; i++) {
        base = (unsigned int)D_002D3340;
        p = (struct Slot *)((i + D_001AFEF8[k]) % 5 * sizeof(struct Slot) + k * sizeof(D_002D3340[0]) + base);
        p->f8C = (float)(i - 2) * 0.800000011920929f + 0.0f;
        p->iA0 = 0x80808080;
    }
    cur = (struct Slot *)((D_001AFEF8[k] + 2) % 5 * sizeof(struct Slot) + k * sizeof(D_002D3340[0]) + (unsigned int)D_002D3340);
    D_001AFF08[k] = -D_001AFF98;
    cur->iA0 = 0xFFFFFFFF;
}

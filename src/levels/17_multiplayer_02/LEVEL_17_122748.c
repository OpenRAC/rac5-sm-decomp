/* RAC5 role
 * Symbol: func_122748
 * Name: AdvanceSlotGroup
 * Kind: descriptive
 * Subsystem: Multiplayer / Skin preview
 * Confidence: medium
 * Behavior: Advances the item counter of group k modulo the item count,
 *   reuses the oldest of its five slots by passing it to func_122510 with the
 *   item two ahead of the counter, and advances the slot ring counter modulo
 *   five. It then spaces the five slots 0.8 apart around zero, dims their
 *   colors to 0x80808080, sets the group value in D_001AFF08 to its start
 *   value and sets the middle slot color to 0xFFFFFFFF.
 * Evidence: The counters D_001AFF00 and D_001AFEF8 are reduced modulo
 *   D_001A8284 and 5, and func_122510 fills a slot for the item index it
 *   receives. What the field at 0x8C moves on screen and what D_001AFF08
 *   measures are read from their use here only.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x122748; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x122748 */
struct Slot {
    char pad00[0x8C];
    float f8C;
    char pad90[0x10];
    unsigned int iA0;
    char padA4[0xC];
    float mB0[20] __attribute__((aligned(16)));
};

extern unsigned int D_001A8284;
extern unsigned int D_001AFEF8[];
extern unsigned int D_001AFF00[];
extern float D_001AFF08[];
extern float D_001AFF98;
extern struct Slot D_002D3340[][5];
extern int func_122510(struct Slot *preview, unsigned int skin_index);

void func_122748(unsigned int k)
{
    int i;
    struct Slot *cur;

    D_001AFF00[k] = (D_001AFF00[k] + 1) % D_001A8284;
    cur = &D_002D3340[k][D_001AFEF8[k]];
    D_001AFEF8[k] = (D_001AFEF8[k] + 1) % 5;
    func_122510(cur, (D_001AFF00[k] + 2) % D_001A8284);
    for (i = 0; i < 5; i++) {
        D_002D3340[k][(i + D_001AFEF8[k]) % 5].f8C = (float)(i - 2) * 0.8f + 0.0f;
        D_002D3340[k][(i + D_001AFEF8[k]) % 5].iA0 = 0x80808080;
    }
    D_002D3340[k][(D_001AFEF8[k] + 2) % 5].iA0 = 0xFFFFFFFF;
    D_001AFF08[k] = D_001AFF98;
}

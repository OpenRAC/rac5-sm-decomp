/* RAC5 role
 * Symbol: func_122D20
 * Name: AdvanceSlotGroup
 * Kind: descriptive
 * Subsystem: Multiplayer / Skin preview
 * Confidence: medium
 * Behavior: Advances the item counter of group k modulo the item count,
 *   reuses the oldest of its five slots by passing it to func_122AE8 with the
 *   item two ahead of the counter, and advances the slot ring counter modulo
 *   five. It then spaces the five slots 0.8 apart around zero, dims their
 *   colors to 0x80808080, sets the group value in D_001BC910 to its start
 *   value and sets the middle slot color to 0xFFFFFFFF.
 * Evidence: The counters D_001BC908 and D_001BC900 are reduced modulo
 *   D_001B4C84 and 5, and func_122AE8 fills a slot for the item index it
 *   receives. What the field at 0x8C moves on screen and what D_001BC910
 *   measures are read from their use here only.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x122D20; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x122D20 */
struct Slot {
    char pad00[0x8C];
    float f8C;
    char pad90[0x10];
    unsigned int iA0;
    char padA4[0xC];
    float mB0[20] __attribute__((aligned(16)));
};

extern unsigned int D_001B4C84;
extern unsigned int D_001BC900[];
extern unsigned int D_001BC908[];
extern float D_001BC910[];
extern float D_001BC9A0;
extern struct Slot D_002E2040[][5];
extern int func_122AE8(struct Slot *preview, unsigned int skin_index);

void func_122D20(unsigned int k)
{
    int i;
    struct Slot *cur;

    D_001BC908[k] = (D_001BC908[k] + 1) % D_001B4C84;
    cur = &D_002E2040[k][D_001BC900[k]];
    D_001BC900[k] = (D_001BC900[k] + 1) % 5;
    func_122AE8(cur, (D_001BC908[k] + 2) % D_001B4C84);
    for (i = 0; i < 5; i++) {
        D_002E2040[k][(i + D_001BC900[k]) % 5].f8C = (float)(i - 2) * 0.8f + 0.0f;
        D_002E2040[k][(i + D_001BC900[k]) % 5].iA0 = 0x80808080;
    }
    D_002E2040[k][(D_001BC900[k] + 2) % 5].iA0 = 0xFFFFFFFF;
    D_001BC910[k] = D_001BC9A0;
}

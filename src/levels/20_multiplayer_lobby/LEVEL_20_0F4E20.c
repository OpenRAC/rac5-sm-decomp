/* RAC5 role
 * Symbol: func_0F4E20
 * Name: AdvanceSlotGroup
 * Kind: descriptive
 * Subsystem: Multiplayer / Skin preview
 * Confidence: medium
 * Behavior: Advances the item counter of group k modulo the item count,
 *   reuses the oldest of its five slots by passing it to func_0F4BE8 with the
 *   item two ahead of the counter, and advances the slot ring counter modulo
 *   five. It then spaces the five slots 0.8 apart around zero, dims their
 *   colors to 0x80808080, sets the group value in D_0011EFB0 to its start
 *   value and sets the middle slot color to 0xFFFFFFFF.
 * Evidence: The counters D_0011EFA8 and D_0011EFA0 are reduced modulo
 *   D_00117344 and 5, and func_0F4BE8 fills a slot for the item index it
 *   receives. What the field at 0x8C moves on screen and what D_0011EFB0
 *   measures are read from their use here only.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0F4E20; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0F4E20 */
struct Slot {
    char pad00[0x8C];
    float f8C;
    char pad90[0x10];
    unsigned int iA0;
    char padA4[0xC];
    float mB0[20] __attribute__((aligned(16)));
};

extern unsigned int D_00117344;
extern unsigned int D_0011EFA0[];
extern unsigned int D_0011EFA8[];
extern float D_0011EFB0[];
extern float D_0011F040;
extern struct Slot D_00205580[][5];
extern int func_0F4BE8(struct Slot *preview, unsigned int skin_index);

void func_0F4E20(unsigned int k)
{
    int i;
    struct Slot *cur;

    D_0011EFA8[k] = (D_0011EFA8[k] + 1) % D_00117344;
    cur = &D_00205580[k][D_0011EFA0[k]];
    D_0011EFA0[k] = (D_0011EFA0[k] + 1) % 5;
    func_0F4BE8(cur, (D_0011EFA8[k] + 2) % D_00117344);
    for (i = 0; i < 5; i++) {
        D_00205580[k][(i + D_0011EFA0[k]) % 5].f8C = (float)(i - 2) * 0.8f + 0.0f;
        D_00205580[k][(i + D_0011EFA0[k]) % 5].iA0 = 0x80808080;
    }
    D_00205580[k][(D_0011EFA0[k] + 2) % 5].iA0 = 0xFFFFFFFF;
    D_0011EFB0[k] = D_0011F040;
}

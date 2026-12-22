/* RAC5 role
 * Symbol: func_0B4AE0
 * Name: FadeTwoSlots
 * Kind: descriptive
 * Subsystem: HUD / Fades
 * Confidence: medium
 * Behavior: For both slots of a small table it counts the countdown down to
 *   0 and moves the level by 8: up while the countdown is not 0, down when it
 *   is 0. The level is then limited to the range 0 to 255.
 * Evidence: D_003284A0 has two slots of 12 bytes. The routine at 0x0B4B98
 *   returns whether the countdown of a slot is not 0 and the one at 0x0B49E0
 *   draws a slot with the same words. The caller at 0x0AFDA8 runs it in the
 *   per-frame update. Which two display elements the slots belong to is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0B4AE0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0B4AE0 */
typedef struct Slot {
    int remaining;
    int level;
    int value;
} Slot;

extern Slot D_003284A0[2];

static __inline__ void AtMost(int *value, const int *high)
{
    if (*value > *high)
        *value = *high;
}

static __inline__ void AtLeast(int *value, const int *low)
{
    if (*value < *low)
        *value = *low;
}

void func_0B4AE0(void)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (D_003284A0[i].remaining != 0)
            D_003284A0[i].remaining--;
        D_003284A0[i].level = D_003284A0[i].remaining == 0 ? D_003284A0[i].level - 8 : D_003284A0[i].level + 8;
        {
            int high = 255;

            AtMost(&D_003284A0[i].level, &high);
        }
        {
            int low = 0;

            AtLeast(&D_003284A0[i].level, &low);
        }
    }
}

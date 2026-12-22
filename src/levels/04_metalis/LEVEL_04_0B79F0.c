/* RAC5 role
 * Symbol: func_0B79F0
 * Name: UpdateScoreSlotFades
 * Kind: descriptive
 * Subsystem: HUD / Score slots
 * Confidence: medium
 * Behavior: Steps the four score slots once. A slot with a running countdown
 *   loses one count. Its level at offset 4 then rises by 8 while the countdown
 *   is not zero, falls by 8 when it is zero, and is kept between 0 and 255.
 *   Returns nothing.
 * Evidence: A neighbour draws the label, points and color of every slot of
 *   D_00342188 whose word at offset 4 is not zero, and another one clears both
 *   words of one slot. The name of the level as a fade is inferred from its
 *   range and step.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0B79F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0B79F0 */
typedef struct {
    int remaining;
    int active;
    int points;
    int label;
    int color;
} Slot;

extern Slot D_00342188[4];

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

void func_0B79F0(void)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        if (D_00342188[i].remaining != 0)
            D_00342188[i].remaining--;
        D_00342188[i].active = D_00342188[i].remaining == 0 ? D_00342188[i].active - 8 : D_00342188[i].active + 8;
        {
            int high = 255;

            AtMost(&D_00342188[i].active, &high);
        }
        {
            int low = 0;

            AtLeast(&D_00342188[i].active, &low);
        }
    }
}

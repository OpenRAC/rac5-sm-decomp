/* RAC5 role
 * Symbol: func_08BF70
 * Name: StepFadeSlot
 * Kind: descriptive
 * Subsystem: HUD / Fade slots
 * Confidence: medium
 * Behavior: Steps one of the eight fade slots. The timer counts down to
 *   zero; while it runs the level rises by 8 per call and afterwards it falls
 *   by 8, always between 0 and 255. A slot with no time left and level 0 is
 *   not touched.
 * Evidence: func_08BF70 is called by LEVEL_01:0x0B3158 for the indexes 0 to
 *   7, and LEVEL_01:0x0B2FC8 clears the same two words of a row of D_00199568.
 *   What is faded with the level is not established here.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x08BF70; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x08BF70 */
typedef struct {
    int timer;
    int level;
    char pad8[0x18];
} Fade;

extern Fade D_00199568[];

static __inline__ void Clamp(int *value, int low, int high)
{
    if (*value > high)
        *value = high;
    if (*value < low)
        *value = low;
}

void func_08BF70(unsigned int i)
{
    if ((D_00199568[i].timer == 0 || --D_00199568[i].timer == 0) && D_00199568[i].level == 0)
        return;
    D_00199568[i].level = D_00199568[i].timer == 0 ? D_00199568[i].level - 8 : D_00199568[i].level + 8;
    Clamp(&D_00199568[i].level, 0, 255);
}

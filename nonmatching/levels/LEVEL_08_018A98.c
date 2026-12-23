/* RAC5 role
 * Symbol: func_018A98
 * Name: UpdateTriggerVolumeBits
 * Kind: descriptive
 * Subsystem: Level / Trigger volumes
 * Confidence: high
 * Behavior: Collects the bit masks of all registered trigger volumes that
 *   contain the player's position, when the check is enabled and a position
 *   exists. It then removes the bits in D_00237F44 and adds the bits in
 *   D_00237F48, passes a nonzero result to func_018B90, and clears both masks.
 * Evidence: A sibling appends volume and mask pairs to the 32-entry table
 *   D_00237E40 and counts them in D_00237F40. func_01A060 returns a position
 *   0x30 bytes into an object, func_08C780 tests a point against a volume and
 *   func_018B90 stores the value in a word that two drawing calls read. What
 *   writes the two correction masks is not established here.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x018A98; the other 19 USA placements of
 *   this function have accepted sources
 */

/* USA LEVEL_08.REL:0x018A98, 244 bytes, 20 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 244 bytes; 6 differing words by position, 6 after alignment; first difference
 * +0x44. No matching credit.
 * Remaining difference: the high halves of the addresses of D_00237F44 and D_00237F48 are
 * exchanged between $s5 and $s6. The names of the variables, which are made from the
 * addresses of the module, decide it: the same source is exact at eleven other levels, and
 * the pass that shares common expressions orders its table by a hash of the names. Which
 * step turns the pair round here is not found. About 1,300 divisions into helpers were
 * measured, 1,000 of them also with the older compiler.
 * Reopen when an original name of one of the two variables is known.
 */
/* LEVEL_08:0x018A98 -- collects the bit masks of the trigger volumes around the player and passes them on. */
typedef struct TriggerVolume TriggerVolume;

typedef struct {
    const TriggerVolume *volume;
    unsigned int bits;
} Trigger;

extern Trigger D_00237E40[32];
extern unsigned int D_00237F40;
extern unsigned int D_00237F44;
extern unsigned int D_00237F48;
extern unsigned char D_00237F58;

extern void func_018B90(unsigned int bits);
extern const float *func_01A060(void);
extern int func_08C780(const TriggerVolume *volume, const float *point);

static __inline__ unsigned char IsUsed(const Trigger *trigger)
{
    return trigger->volume != 0;
}

static __inline__ unsigned char Contains(const Trigger *trigger, const float *point)
{
    return func_08C780(trigger->volume, point) != 0;
}

void func_018A98(void)
{
    unsigned int bits = 0;
    const float *point = func_01A060();

    if (D_00237F58 && point) {
        unsigned int i;

        for (i = 0; i < D_00237F40; i++) {
            if (IsUsed(&D_00237E40[i]) && Contains(&D_00237E40[i], point))
                bits |= D_00237E40[i].bits;
        }
    }
    bits &= ~D_00237F44;
    bits |= D_00237F48;
    if (bits)
        func_018B90(bits);
    D_00237F44 = 0;
    D_00237F48 = 0;
}

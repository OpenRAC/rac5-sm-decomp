/* RAC5 role
 * Symbol: func_184810
 * Name: FinishStage
 * Kind: inferred
 * Subsystem: Level scripting / Progress
 * Confidence: medium
 * Behavior: Puts the object into state 2, clears its timer and one flag bit,
 *   and sets one bit for two entries that belong to the current level number.
 * Evidence: func_026550 stores one bit of a halfword table entry, and the
 *   accepted movie end handler of the same module uses the same two entries of
 *   the level number D_002043F0. What the bit unlocks is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x184810; one complete USA placement
 */

/* LEVEL_09.REL:0x184810 */
typedef struct {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0x1E];
    int flags;
    char pad_68[8];
    int timer;
} Actor;

extern int D_002043F0;
extern void func_026550(int offset, unsigned short value, unsigned char index);

static __inline__ void MarkStage(int stage, int index)
{
    int offset = (stage - 1) * 2;

    func_026550(offset + 4, 1, index);
    func_026550(offset + 0xA2, 1, index);
}

void func_184810(Actor *actor)
{
    int stage = D_002043F0;

    actor->state = 2;
    actor->timer = 0;
    actor->flags &= ~0x10;
    MarkStage(stage, 1);
}

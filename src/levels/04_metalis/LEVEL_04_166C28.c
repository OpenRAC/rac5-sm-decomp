/* RAC5 role
 * Symbol: func_166C28
 * Name: ClankRamTorsoApplyPose
 * Kind: inferred
 * Subsystem: Actors / Clank ram torso
 * Confidence: medium
 * Behavior: Applies the ram torso's pose rotation and then its swing to the
 *   shared orientation record. The swing phase advances only while the
 *   object's mode byte at 0x45 is zero. Returns nothing.
 * Evidence: The body lies among the slots of the class ClankRamTorso, and
 *   its state offsets 0x100 and 0x128 are members that the update callback of
 *   that class steps. func_1F4D40 builds a rotation from the pose amount and
 *   func_1F4960 advances a swing unless its second argument is set. The
 *   original name is unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x166C28; one complete USA placement
 */

/* LEVEL_04.REL:0x166C28 */
typedef struct {
    float rate;
    char pad04[0x0C];
    float lift;
    char pad14[0x14];
} Swing;

typedef struct {
    char pad000[0x100];
    Swing swing;
    float pose;
} RamState;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x12];
    RamState *state;
} Actor;

extern void func_1F4D40(const float *amount, int short_period);
extern void func_1F4960(Swing *swing, int frozen);

void func_166C28(Actor *object)
{
    RamState *state = object->state;

    func_1F4D40(&state->pose, 1);
    func_1F4960(&state->swing, object->mode != 0);
}

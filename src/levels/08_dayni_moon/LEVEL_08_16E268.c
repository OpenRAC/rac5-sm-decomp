/* RAC5 role
 * Symbol: func_16E268
 * Name: ClankSawTorsoApplyPose
 * Kind: inferred
 * Subsystem: Actors / Clank saw torso
 * Confidence: medium
 * Behavior: Applies the saw torso's pose rotation and then its swing to the
 *   shared orientation record. The swing phase advances only while the
 *   object's mode byte at 0x45 is zero. Returns nothing.
 * Evidence: The state offsets 0xB0 and 0xD8 are the same members that the
 *   torso's update callback, the body at LEVEL_04:0x167138, steps. func_220348
 *   builds a rotation from the pose amount and func_21FF68 advances a swing
 *   phase unless its second argument is set. The original name is unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x16E268; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x16E268 */
typedef struct {
    float rate;
    char pad04[0x0C];
    float lift;
    char pad14[0x14];
} Swing;

typedef struct {
    char pad00[0xB0];
    Swing swing;
    float pose;
} SawState;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x12];
    SawState *state;
} Actor;

extern void func_220348(const float *amount, int short_period);
extern void func_21FF68(Swing *swing, int frozen);

void func_16E268(Actor *object)
{
    SawState *state = object->state;

    func_220348(&state->pose, 1);
    func_21FF68(&state->swing, object->mode != 0);
}

/* RAC5 role
 * Symbol: func_16B920
 * Name: TakeHitWhenReady
 * Kind: inferred
 * Subsystem: Enemies / Damage
 * Confidence: medium
 * Behavior: Does nothing while the timer of the object is above zero.
 *   Otherwise it clears one flag bit of an optional child object, stores the
 *   scaled amount in the state record, starts the hit effect, moves the object
 *   to state 4 and sets the timer to 30. Always returns 0.
 * Evidence: func_203D68 receives the object, its attacker, a target position
 *   and a scale, and func_16BAB0 takes the old and the new state. The function
 *   is only reached through a pointer; the unread parameters follow the
 *   registers used and their meaning is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x16B920; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x16B920 */
typedef struct {
    char pad_00[0x64];
    int flags;
} Child;

typedef struct Owner Owner;

typedef struct {
    Child *child;
    char pad_04[0xF0];
    unsigned int amount;
} State;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0x12];
    State *record;
    char pad_5C[0x14];
    float timer;
} Obj;

extern unsigned int func_233E00(float value);
extern void func_203D68(Obj *object, Owner *owner, float *target, char *table, float scale);
extern void func_16BAB0(Obj *object, unsigned char from, unsigned char to);
extern char D_00278960[];

int func_16B920(Obj *object, int a1, int a2, float *target, int a4, Owner *owner, float scale)
{
    State *record = object->record;

    if (object->timer > 0.0f)
        return 0;
    if (record->child != 0)
        record->child->flags &= ~0x1000;
    record->amount = func_233E00(scale * 30.0f);
    func_203D68(object, owner, target, D_00278960, scale);
    func_16BAB0(object, object->state, 4);
    object->timer = 30.0f;
    return 0;
}

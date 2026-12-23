/* RAC5 role
 * Symbol: func_18E418
 * Name: DrawWeaponSprite
 * Kind: inferred
 * Subsystem: Weapons / Callbacks
 * Confidence: medium
 * Behavior: Drawing callback of an attached object. Steps the wobble record
 *   of the state without freezing it, multiplies three values of the shared
 *   record 0 by 0.85, and draws the sprite of the state above the object with
 *   a size of one twenty-fifth of the amount kept in the state.
 * Evidence: func_21FF68 is the wobble step, func_093F68 returns one
 *   0x30-byte shared record by index, and func_035D10 projects the object
 *   position and queues a sprite. The activation code of the object stores the
 *   address of this body in its handler record. What the amount measures is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x18E418; one complete USA placement
 */

/* LEVEL_08.REL:0x18E418 */
typedef struct WeaponState {
    char pad_00[0x18];
    char wobble[0x28];
    float amount;
    char pad_44;
    unsigned char sprite;
} WeaponState;

typedef struct Object {
    char pad_00[0x58];
    WeaponState *state;
} Object;

typedef struct DisplayRecord {
    char pad_00[0x10];
    float scale[3];
} DisplayRecord;

struct Wob;
extern void func_21FF68(struct Wob *wobble, int frozen);
extern char *func_093F68(int index);
extern void func_035D10(Object *object, int sprite, float size, float height);

static inline void ScaleVector(float *v, float s)
{
    v[0] *= s;
    v[1] *= s;
    v[2] *= s;
}

void func_18E418(Object *object)
{
    WeaponState *state = object->state;

    func_21FF68((struct Wob *)state->wobble, 0);
    ScaleVector(((DisplayRecord *)func_093F68(0))->scale, 0.85f);
    func_035D10(object, state->sprite, state->amount / 25.0f, 1.5f);
}

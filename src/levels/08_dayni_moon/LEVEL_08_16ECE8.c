/* RAC5 role
 * Symbol: func_16ECE8
 * Name: UpdateWeaponWobble
 * Kind: inferred
 * Subsystem: Weapons / Callbacks
 * Confidence: medium
 * Behavior: Second drawing callback of a weapon object. Passes the turn
 *   amount kept in the weapon state to func_220348 with the short period and
 *   steps the wobble record of the state with func_21FF68, which stays frozen
 *   while the state byte of the object is not zero.
 * Evidence: func_21FF68 advances a phase and applies the swing to a shared
 *   record unless its second argument is set, and func_220348 applies a
 *   rotation from an amount. The address of this body is stored by the
 *   activation code that follows it in the module. Which weapon it belongs to
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x16ECE8; one complete USA placement
 */

/* LEVEL_08.REL:0x16ECE8 */
typedef struct WeaponState {
    char pad_00[0x9C];
    char wobble[0x28];
    float turn;
} WeaponState;

typedef struct Object {
    char pad_00[0x45];
    unsigned char state_byte;
    char pad_46[0x12];
    WeaponState *state;
} Object;

struct Wob;
extern void func_220348(const float *amount, int short_period);
extern void func_21FF68(struct Wob *wobble, int frozen);

void func_16ECE8(Object *object)
{
    WeaponState *state = object->state;

    func_220348(&state->turn, 1);
    func_21FF68((struct Wob *)state->wobble, object->state_byte != 0);
}

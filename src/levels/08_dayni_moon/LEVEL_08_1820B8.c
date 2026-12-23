/* RAC5 role
 * Symbol: func_1820B8
 * Name: UpdateFlingerVehicleParts
 * Kind: descriptive
 * Subsystem: Moby / EnemyBotFlingerVehicle
 * Confidence: medium
 * Behavior: Callback of the flinger vehicle that updates its attached parts:
 *   the exhaust effects, the two attached frames, and then the banking of one
 *   transform from the movement values in the state data and joint 6 of the
 *   object.
 * Evidence: The address is stored in a callback slot of the object's class
 *   data by the setup of the enemy bot flinger vehicle. func_036130 updates
 *   the exhaust effects, func_036B58 rebuilds the two attached frames and
 *   func_035B08 reads the joint, damps an angle and turns the transform. That
 *   joint 6 is the body of the vehicle is inferred from the use.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1820B8; one complete USA placement
 */

/* LEVEL_08.REL:0x1820B8 */
struct Ctx;
struct Mat;

typedef struct {
    char pad000[0xB4];
    char context[0x9C];
    struct Mat *body;
    char pad154[0xC];
    float velocity;
} State;

typedef struct {
    char pad00[0x58];
    State *state;
} Object;

extern void func_036130(Object *object);
extern void func_036B58(Object *object);
extern void func_035B08(struct Ctx *context, Object *object, struct Mat *body, float *velocity, int joint);

void func_1820B8(Object *object)
{
    State *state = object->state;

    func_036130(object);
    func_036B58(object);
    func_035B08((struct Ctx *)state->context, object, state->body, &state->velocity, 6);
}

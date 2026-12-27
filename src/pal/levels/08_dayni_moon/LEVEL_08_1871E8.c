/* RAC5 role
 * Symbol: func_1871E8
 * Name: UpdateVehicleEffects
 * Kind: inferred
 * Subsystem: Effects / Vehicle damage
 * Confidence: medium
 * Behavior: Per-frame handler of an object whose state holds a health value
 *   with a maximum of 20. It draws the sprite of the object above it with the
 *   health share as size, updates an effect record, moves the matrix of the
 *   state with func_035B08, updates the damage effects with the health share
 *   and the height value of the object, and updates the flame effect.
 * Evidence: The setup at LEVEL_04:0x17B310 stores 20.0 in the same health
 *   field and puts this address in the handler table of the object.
 *   func_035D10 draws a sprite above an object, func_21AEB8 turns the missing
 *   health into a damage stage and func_20CA00 updates flames. The purpose of
 *   func_20ED60 and the kind of object are not established.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x188528
 */

/* LEVEL_08.REL:0x188528 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct CallbackObject;
struct Transform;
struct EffectParameters;
struct UpdateParameters;

struct LightEffect {
    unsigned short mode;
    char pad02[2];
    unsigned short handle;
    char pad06[2];
    void *instance;
    char pad0C[0xC];
};

struct Effect {
    char pad00[0x24];
    float amount;
    unsigned char mode;
};

struct CallbackState {
    char pad00[4];
    float rate;
    char pad08[0x88];
    struct LightEffect light;
    struct Effect effect;
    char padD4[0x30];
    struct Transform *transform;
    char pad108[8];
    float amount;
    float velocity;
    char pad118[2];
    unsigned char index;
};

struct CallbackObject {
    char pad00[0x34];
    float y;
    char pad38[0x20];
    struct CallbackState *state;
};

extern float D_002576AC;
extern struct EffectParameters D_00278F38;
extern int D_00278EA0;
extern const struct UpdateParameters D_00278F18;

extern void func_035D10(struct CallbackObject *object, unsigned int index,
                        float amount, float phase);
extern void func_20ED60(struct Effect *effect, int object,
                        struct EffectParameters *parameters);
extern void func_035B08(struct CallbackState *state, int object,
                        struct Transform *transform, float *velocity, int mode);
extern void func_21AEB8(struct LightEffect *light, struct Transform *transform,
                        struct CallbackObject *object, float amount, float y);
extern void func_20CA00(struct CallbackObject *object,
                        const struct UpdateParameters *parameters, float step);

void func_1871E8(struct CallbackObject *object)
{
    struct CallbackState *state = object->state;
    float amount = state->amount / 20.0f;

    func_035D10(object, state->index, amount, D_002576AC);
    func_20ED60(&state->effect, (int)object, &D_00278F38);
    func_035B08(state, (int)object, state->transform, &state->velocity, D_00278EA0);
    func_21AEB8(&state->light, state->transform, object, state->amount / 20.0f, object->y);
    func_20CA00(object, &D_00278F18, (0.16666667f * STEP));
}

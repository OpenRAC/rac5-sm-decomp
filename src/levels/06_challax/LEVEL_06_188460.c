/* RAC5 role
 * Symbol: func_188460
 * Name: DrawScaledBillboard
 * Kind: descriptive
 * Subsystem: Effects / Billboard
 * Confidence: medium
 * Behavior: Draw callback of an effect object. It builds a vector whose
 *   three components are the size stored in the object's state and draws the
 *   shared layered billboard at the object's matrix with that size, the fixed
 *   offset vector and full alpha.
 * Evidence: func_074A58 is the renderer of the layered billboard and
 *   receives the animation at offset 0x10 of the state, D_00383A28 as the
 *   billboard and D_00206CF8 as the offset. The update of the same object
 *   registers this function as its draw callback. The game object it belongs
 *   to is not known by name.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x188460; one complete USA placement
 */

/* LEVEL_06.REL:0x188460 */
typedef struct {
    float x, y, z;
} Vec3;

struct Matrix;
struct Billboard;

typedef struct {
    float amount;
    float field_04;
    float scroll[8];
} Animation;

typedef struct {
    char pad_00[0x8];
    float size;
    char pad_0C[4];
    Animation animation;
} State;

typedef struct {
    float matrix[16];
    char pad_40[0x18];
    State *state;
} Object;

extern struct Billboard D_00383A28;
extern const Vec3 D_00206CF8;

extern void *memset(void *dst, int value, unsigned int size);
extern void func_074A58(const Animation *animation, const struct Billboard *billboard, const struct Matrix *matrix, const Vec3 *offset, const Vec3 *size, unsigned int alpha);

static __inline__ Vec3 Uniform(const float *value)
{
    Vec3 v;

    memset(&v, 0, sizeof(v));
    v.x = *value;
    v.y = *value;
    v.z = *value;
    return v;
}

static __inline__ Vec3 GetSize(State *state)
{
    Vec3 size = Uniform(&state->size);

    return size;
}

static __inline__ void Draw(Animation *animation, Object *object, Vec3 size)
{
    func_074A58(animation, &D_00383A28, (const struct Matrix *)object->matrix, &D_00206CF8, &size, 0xFFFFFFFF);
}

void func_188460(void *context, Object *object)
{
    State *state = object->state;

    Draw(&state->animation, object, GetSize(state));
}

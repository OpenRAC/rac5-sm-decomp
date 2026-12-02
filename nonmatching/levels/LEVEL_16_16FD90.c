/* USA LEVEL_16.REL:0x16FD90, paired particle emissions at transformed points. */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct State {
    char pad00[0x34];
    Vec3 position;
} State;

typedef struct Object {
    char pad00[0x20];
    Vec3 axis;
    char pad2C[0x2C];
    State *state;
} Object;

extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);
extern void func_1044F0(Vec4 *, Object *, Vec4 *);
extern void func_0CB880(int, Vec4 *, Vec3 *, float, float, float, unsigned int,
                        unsigned int, float, float, int, float, int, int);
extern void func_0CB760(int, Vec4 *, unsigned int, int, int, int, int,
                        float, float, float);

static __inline__ void emit(Object *object, Vec4 *position)
{
    Vec3 velocity;
    float angle, x, y, spread;

    velocity.z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-9f - 3.1415927f;
    x = cosf(angle);
    y = sqrtf(1.0f - x * x);
    if (angle < 0.0f)
        y = -y;
    spread = sqrtf(1.0f - velocity.z * velocity.z);
    velocity.x = x * spread + object->axis.x * -2.0f;
    velocity.y = y * spread + object->axis.y * -2.0f;
    velocity.z += object->axis.z * -2.0f;
    func_0CB880(1, position, &velocity, 0.03f, 0.5f, 0.01f, 0xFF2085E3U,
                0x00FFFFFFU, 0.003f, 0.3f, 0, 1.0f, 3, 0);
    spread = (float)rand() * 4.656612873077393e-10f * 0.2f + 0.0f;
    func_0CB760(0, position, 0xFFFFFFFFU, 0xFF, 7, 0, -1,
                spread, 0.0f, 0.017f);
}

void func_16FD90(Object *object)
{
    const Vec3 *pos = &object->state->position;
    Vec4 first, second;

    first.x = pos->x;
    first.y = pos->y;
    first.z = pos->z;
    first.w = 1.0f;
    second.x = first.x + 0.292f;
    second.y = first.y + 0.0f;
    second.z = first.z + 0.0f;
    func_1044F0(&first, object, &first);
    func_1044F0(&second, object, &second);
    emit(object, &first);
    emit(object, &second);
}

/* USA linked trial with pinned GCC and gnu-ee-trial (-quiet -O2 -G0).
 * 1132/1276 bytes and 301 differing words. First difference at +0x0.
 * The first point retains its W initialization. The emitters read only XYZ.
 * Recover the inlined random-direction block and the lifetimes through each emission.
 */

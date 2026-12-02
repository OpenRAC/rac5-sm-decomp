/* USA LEVEL_06 0x1AFA28, pinned with gnu-ee-trial.
 * Linked body 1156/1276 bytes, 303 differing words.
 * First differing word at +0x0.
 * Recheck the spawner argument lifetimes with the anchor offset and burst per-placement data reviewed.
 */

/* Emits two bursts from adjacent points in the object's local frame. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

typedef struct {
    unsigned char unused[0x28];
    Vec3 anchor;
} State;

typedef struct {
    Mat4 transform;
    unsigned char unused[0x18];
    const State *state;
} Object;

extern void transform_point(Vec3 *, Mat4 *, Vec3 *) __asm__("func_11C388");
extern void func_0D6B40(unsigned char, const Vec3 *, const Vec3 *,
                        unsigned int, unsigned int, unsigned char, unsigned char,
                        int, float, float, float, float, float, float);
extern void func_0D6A20(int, const Vec3 *, unsigned int, unsigned int,
                        int, int, unsigned int, float, float, float);
extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);

static inline void emit_burst(const Vec3 *origin, const float *basis, Vec3 *velocity)
{
    float angle;
    float cosine;
    float sine;
    float radius;

    velocity->z = (float)rand() * 9.313225746e-10f - 1.0f;
    angle = (float)rand() * 2.925836240e-9f - 3.141592741f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radius = sqrtf(1.0f - velocity->z * velocity->z);

    velocity->x = cosine * radius + basis[0] * -2.0f;
    velocity->y = sine * radius + basis[1] * -2.0f;
    velocity->z += basis[2] * -2.0f;
    func_0D6B40(1, origin, velocity, 0xff2085e3U, 0x00ffffffU, 0, 3, 0,
                0.030000001192092896f, 0.5f, 0.01f, 0.003f, 0.3f, 1.0f);
    func_0D6A20(0, origin, 0xffffffffU, 0xff, 7, 0, 0xffffffffU,
                (float)rand() * 4.656612873e-10f * 0.2f + 0.0f, 0.0f,
                0.017000000923871994f);
}

void func_1AFA28(Object *object)
{
    const float *basis = &object->transform.m[8];
    Vec3 first;
    Vec3 second;
    Vec3 velocity;

    first = object->state->anchor;
    second.x = first.x + 0.292f;
    second.y = first.y + 0.0f;
    second.z = first.z + 0.0f;
    transform_point(&first, &object->transform, &first);
    transform_point(&second, &object->transform, &second);

    emit_burst(&first, basis, &velocity);
    emit_burst(&second, basis, &velocity);
}

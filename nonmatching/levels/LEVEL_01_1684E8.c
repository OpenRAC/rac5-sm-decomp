/* LEVEL_01.REL:0x1684E8. Sample successive rotations around the view axis. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

typedef struct {
    float scale[4][6];
    Vec3 direction[3][6];
} Spread;

typedef struct {
    Mat4 transform;
    char pad40[0x18];
    Spread *spread;
} Obj;

extern char *func_0011D8(void);
extern void func_123CB8(float *rotation, float x, float y, float z, float angle);
extern void RotatePoint(Vec3 *out, Mat4 *matrix, Vec3 *point)
    __asm__("func_125E78");
extern int rand(void);
extern float sqrtf(float);
extern Mat4 D_00217DC0;

static inline void Normalize(Vec3 *v)
{
    float length_squared = v->x * v->x + v->y * v->y + v->z * v->z;
    if (!(length_squared < 2.384185791015625e-7f)) {
        float inv_length = 1.0f / sqrtf(length_squared);
        v->x *= inv_length;
        v->y *= inv_length;
        v->z *= inv_length;
    }
}

static inline float RandRange(float lo, float hi)
{
    return (float)rand() * 4.656612873077393e-10f * (hi - lo) + lo;
}

void func_1684E8(Obj *obj)
{
    Mat4 rotation;
    Vec3 axis, direction, turn;
    Mat4 *camera;
    Spread *spread;
    unsigned i, j;
    const float outer_angle = 0.17453294f;
    const float step = 2.0943952f;
    const float first_turn = 2.3561945f;
    const float remaining_turn = 1.0471976f;

    camera = func_0011D8() ? (Mat4 *)func_0011D8() : &D_00217DC0;
    spread = obj->spread;
    axis.x = camera->m[12] - obj->transform.m[12];
    axis.y = camera->m[13] - obj->transform.m[13];
    axis.z = camera->m[14] - obj->transform.m[14];
    Normalize(&axis);

    direction.x = camera->m[5] * axis.z - camera->m[6] * axis.y;
    direction.y = camera->m[6] * axis.x - camera->m[4] * axis.z;
    direction.z = camera->m[4] * axis.y - camera->m[5] * axis.x;
    Normalize(&direction);

    for (i = 0; i < 3; ++i) {
        float accumulated = 0.0f;
        float angle = RandRange(-outer_angle, outer_angle) + step;

        func_123CB8(rotation.m, axis.x, axis.y, axis.z, angle);
        RotatePoint(&direction, &rotation, &direction);
        spread->direction[i][0] = direction;
        spread->scale[i][0] = RandRange(0.3f, 0.6f);
        turn = direction;

        for (j = 1; j < 4; ++j) {
            if (j == 1)
                angle = RandRange(-first_turn, first_turn);
            else
                angle = RandRange(-remaining_turn, remaining_turn);

            if ((0.0f < accumulated && 0.0f < angle) ||
                (accumulated < 0.0f && angle < 0.0f))
                angle = -angle;

            func_123CB8(rotation.m, axis.x, axis.y, axis.z, angle);
            RotatePoint(&turn, &rotation, &turn);
            spread->direction[i][j] = turn;
            if (j < 3)
                spread->scale[i][j] = RandRange(0.3f, 0.6f);
            else
                spread->scale[i][j] = RandRange(0.4f, 0.8f);
            accumulated += angle;
        }
    }
}

/* Isolated link at LEVEL_01.REL 0x1684E8 with gnu-ee-trial-divpad / gnu-ee-trial:
 * 1288 of 1308 bytes, 307 differing words, first at +0x0.
 * Recover the lifetime of the three vectors and the two nested loop counters,
 * then check the named calls at all 16 placements with independently verified
 * camera bindings.
 */

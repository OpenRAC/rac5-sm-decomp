/* LEVEL_15/21:0x135DE8 rebuilds the ship transform at a supplied point. */

/* USA LEVEL_15 and LEVEL_21, gnu-ee-trial-divpad.
 * 836 of 836 linked bytes in length, 192 differing words.
 * First differing word at body offset 0x8.
 * Reopen when further source evidence is available. Recover matrix and vector lifetimes across the two basis-building sequences.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axes[3], position;
} Transform;

typedef struct {
    Transform basis;
    char pad30[0x30];
    Vec3 origin;
} World;

typedef struct {
    char pad00[0x84];
    Vec3 inputPoint;
    char pad90[0x78];
    float tiltX;
    char pad10C[8];
    float tiltY;
} Ship;

extern Ship D_002F4F88;
extern World D_002F3D68;
extern Transform D_002F5024;
extern Vec3 D_002ECBA8;
extern Vec3 D_0016C618;

extern float sqrtf(float);
extern float asinf(float);
extern float cosf(float);
extern void func_0EABF0(Vec3 *, Transform *, Vec3 *);
extern void func_0EB788(float *, float *, float *, int);
extern void func_0EB1F8(float *, float *, Vec3 *);
extern void func_0EB068(void *, float, float);
extern void func_0EC7A8(Transform *, Transform *, Transform *);
extern void func_0EBC60(Vec3 *, Vec3 *, Vec3 *, Vec3 *);
extern void func_0EC3A0(float *, float *, float *);

static __inline__ float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

void func_135DE8(Vec3 *point)
{
    World *world = &D_002F3D68;
    Transform *ship = &D_002F5024;
    Vec3 position, relative, local, direction, tilt, unit, upright;
    Transform rotation, bank;
    float length, yaw, pitch, angle, cosine, sine, inv;

    D_002F4F88.inputPoint = *point;
    func_0EABF0(&position, &world->basis, point);
    relative.x = position.x - world->origin.x;
    relative.y = position.y - world->origin.y;
    relative.z = position.z - world->origin.z;
    func_0EB788(&local.x, &world->basis.axes[0].x, &relative.x, 0);
    length = LengthSquared(&local);
    if (length < 2.384185791015625e-7f) {
        direction.x = D_0016C618.x;
        direction.y = D_0016C618.y;
        direction.z = D_0016C618.z;
    } else {
        inv = 1.0f / sqrtf(length);
        direction.x = inv * local.x;
        direction.y = inv * local.y;
        direction.z = inv * local.z;
    }

    func_0EB1F8(&yaw, &pitch, &direction);
    yaw *= 0.75f;
    func_0EB068(&rotation, yaw, pitch);
    func_0EC7A8(ship, &rotation, &world->basis);
    ship->position = position;

    tilt.x = D_002F4F88.tiltX;
    tilt.y = D_002F4F88.tiltY;
    tilt.z = 1.0f;
    inv = 1.0f / sqrtf(LengthSquared(&tilt));
    unit.x = inv * tilt.x;
    unit.y = inv * tilt.y;
    unit.z = inv * tilt.z;
    angle = asinf(unit.x);
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    upright.x = sine;
    upright.y = cosine;
    upright.z = 0.0f;
    func_0EBC60(&bank.axes[0], &bank.axes[1], &unit, &upright);
    bank.axes[2] = unit;
    bank.position.x = 0.0f;
    bank.position.y = 0.0f;
    bank.position.z = 0.0f;
    func_0EC3A0(&ship->axes[0].x, &bank.axes[0].x, &ship->axes[0].x);
    D_002ECBA8 = position;
}

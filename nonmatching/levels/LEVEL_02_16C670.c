/* Retained reconstruction for LEVEL_02.REL [0x16C670, 0x16C98C).
 *
 * The gnu-ee-trial-divpad SN link emitted 748 of 796 bytes. 196 words differ. First
 * difference +0x0.
 *
 * Pair array and unsigned count. The collision and path checks both return values that
 * control writeback. Two square-root fallback sites use the named import.
 *
 * Resolve the return-value contracts at 014C20 and 0346E8, then recover the vector temporary
 * lifetimes across those calls.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char pad00[0x30];
    Vec3 position;
} Object;

typedef struct {
    unsigned char pad00[8];
    float x, z;
} Limits;

typedef struct {
    Object *object;
    Limits *limits;
} Member;

typedef struct {
    Member *member;
    unsigned char pad04[0x28];
} Pair;

extern float D_0024C650[16];
extern float sqrtf(float);
extern int func_014C20(Vec3 *, float *, int, float);
extern int func_0346E8(Limits *, const Vec3 *);

void func_16C670(const Pair *pairs, unsigned int count)
{
    unsigned int i;
    const float epsilon = 9.999999440e-11f;

    for (i = 0; i < count; ++i) {
        Member *member = pairs[i].member;
        Vec3 *position = &member->object->position;
        float dx = position->x - D_0024C650[12];
        float dz = position->z - D_0024C650[14];
        float distance_squared = dx * dx + dz * dz;
        float distance;
        float gap;
        float move_x, move_z, limit_x, limit_z;
        Vec3 proposed;

        if (!(distance_squared < 0.49f))
            continue;

        if (distance_squared < epsilon) {
            distance = 0.0f;
            dx = 0.0f;
            dz = 1.0f;
        } else {
            float inverse;
            distance = sqrtf(distance_squared);
            inverse = 1.0f / distance;
            dx *= inverse;
            dz *= inverse;
        }

        gap = 0.7f - distance;
        proposed.x = position->x + dx * gap;
        proposed.z = position->z + dz * gap;
        proposed.y = position->y;

        limit_x = member->limits->x - member->object->position.x;
        limit_z = member->limits->z - member->object->position.z;
        distance_squared = limit_x * limit_x + limit_z * limit_z;
        if (distance_squared > epsilon) {
            float inverse = 1.0f / sqrtf(distance_squared);
            limit_x *= inverse;
            limit_z *= inverse;
            if (limit_x * dx + limit_z * dz < -0.95f) {
                if (limit_z * dx - limit_x * dz > 0.0f) {
                    move_x = dz;
                    move_z = -dx;
                } else {
                    move_x = -dz;
                    move_z = dx;
                }
                proposed.x += move_x * 0.1f;
                proposed.z += move_z * 0.1f;
            }
        }

        if (func_014C20(&proposed, 0, 0, 0.2f) &&
            func_0346E8(member->limits, &proposed)) {
            position->x = proposed.x;
            position->y = proposed.y;
            position->z = proposed.z;
        }
    }
}

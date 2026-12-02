/* LEVEL_01.REL:0x0124E8 adds a distance-weighted impulse to each active camera. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char padding_00[0x30];
    Vec3 position;
} Camera;

extern Vec3 D_0022F588[2];
extern void func_001000(unsigned int);
extern char *func_0011D8(void);
extern void func_121900(float *, float, float);
extern int rand(void);
extern float sqrtf(float);
extern float fabsf(float);

void func_0124E8(const Vec3 *origin, float inner, float outer, float push,
                 float min_jitter, float max_jitter)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        const Camera *camera;
        Vec3 delta, displacement;
        float random_axis[3];
        float distance, jitter, random_value, folded_distance, quotient;

        func_001000(i);
        camera = (const Camera *)func_0011D8();
        if (camera == 0)
            continue;

        delta.x = camera->position.x - origin->x;
        delta.y = camera->position.y - origin->y;
        delta.z = camera->position.z - origin->z;
        distance = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (!(distance < outer))
            continue;

        random_value = (float)rand() * 4.656612873077393e-10f;
        jitter = min_jitter + (max_jitter - min_jitter) * random_value;
        if (inner < distance) {
            float weight = 1.0f - (distance - inner) / (outer - inner);
            jitter *= weight;
            push *= weight;
        }

        if (distance < 1.0000001111620804e-06f) {
            displacement.x = 0.0f;
            displacement.y = push;
            displacement.z = 0.0f;
        } else {
            float scale = push * (1.0f / sqrtf(distance));
            displacement.x = scale * delta.x;
            displacement.y = scale * delta.y;
            displacement.z = scale * delta.z;
        }

        random_value = (float)rand();
        quotient = (float)(int)(random_value * 7.826379260222893e-06f);
        folded_distance = (random_value - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f;
        func_121900(random_axis, random_value, fabsf(folded_distance));
        D_0022F588[i].x = (D_0022F588[i].x + displacement.x) + jitter * random_axis[0];
        D_0022F588[i].y = (D_0022F588[i].y + displacement.y) + jitter * random_axis[1];
        D_0022F588[i].z = (D_0022F588[i].z + displacement.z) + jitter * random_axis[2];
    }
}

/* USA REL, pinned -O2 -G0. 17 isolated placements.
 * Representative body 720/712 bytes, 170 differing words, first difference +0xC.
 * Remaining work
 * Trace the camera slot liveness across the second rand call and check the mixed division
 * padding.
 */

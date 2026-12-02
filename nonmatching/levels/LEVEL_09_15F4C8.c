/* USA LEVEL_09.REL [0x15F4C8, 0x15F7C8).
 * Isolated link with pinned (-quiet -O2 -G0), gnu-ee-trial and SN ld.
 * LEVEL_09: 728/768 linked bytes, 189 differing words,
 * first differing word +0x0.
 *
 * Retry: Recover the scope of the two horizontal snapshots around the correction call and
 * compare the frame and first memset position.
 */

typedef struct {
    float x, y, z, w;
} Position;

typedef struct {
    float selectedX;
    float selectedZ;
    char pad08[0x30];
    void *region;
} State;

typedef struct {
    char pad00[0x30];
    Position position;
    char pad40[0x14];
    State *state;
} Object;

typedef struct {
    char pad00[0xC];
    float distance;
} QuerySettings;

extern QuerySettings D_00216E78;
extern void *memset(void *dst, int byte, unsigned int count);
extern int rand(void);
extern float cosf(float angle);
extern float sinf(float angle);
extern void func_0818A8(void *region, Position *pos);
extern int func_02F540(void *state, float *pos, int test);
extern int func_01F960(float *distance, float *hit, Position *pos, int mask, int options, float height);
extern int func_15F7E0(Object *obj, Position *pos);

int func_15F4C8(Object *obj)
{
    Position candidate;
    float hit[8];
    float distance;
    State *state = obj->state;
    unsigned int attempt = 0;
    float x, z, dx, dz, angle, radius;
    int found = 0;

    do {
        memset(&candidate, 0, sizeof(candidate));
        candidate.w = 1.0f;
        if (state->region != 0) {
            func_0818A8(state->region, &candidate);
            candidate.y = obj->position.y;
        } else {
            angle = (float)rand() * 4.6566129e-10f;
            angle = (angle + angle) * 3.1415927f;
            candidate.x = cosf(angle);
            candidate.z = sinf(angle);
            radius = (float)rand() * 4.6566129e-10f * 5.0f + 5.0f;
            candidate.x = candidate.x * radius + obj->position.x;
            candidate.z = candidate.z * radius + obj->position.z;
        }
        x = candidate.x;
        z = candidate.z;
        func_02F540(state, &candidate.x, 0);
        dx = x - candidate.x;
        dz = z - candidate.z;
        if (!(__builtin_fabsf(dx) <= 1.0e-5f) && !(__builtin_fabsf(dz) <= 1.0e-5f)) {
            candidate.x += dx * 0.4f;
            candidate.z += dz * 0.4f;
            func_02F540(state, &candidate.x, 0);
        }
        candidate.y = obj->position.y + 0.25f;
        distance = 100.0f;
        func_01F960(&distance, hit, &candidate, 0x28, 0, candidate.y - D_00216E78.distance);
        if (!(0.5f < distance) && func_15F7E0(obj, &candidate)) {
            found = 1;
            break;
        }
    } while (++attempt < 10);

    if (!found) {
        memset(&candidate, 0, sizeof(candidate));
        candidate.x = obj->position.x;
        candidate.z = obj->position.z;
        candidate.w = 1.0f;
        func_02F540(state, &candidate.x, 0);
    }
    state->selectedX = candidate.x;
    state->selectedZ = candidate.z;
    return found;
}

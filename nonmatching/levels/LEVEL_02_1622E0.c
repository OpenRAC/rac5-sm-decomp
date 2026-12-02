/* USA LEVEL_02.REL 0x1622E0, 292-byte candidate.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 292 bytes, 53 differing words, first at +0x4.
 * Entry state and FP live ranges differ. The named sqrtf fallback exists
 * at a shifted offset.
 * To reopen, recover the inline planar normalization form that spills
 * the x/y/z record and aligns the named fallback.
 */

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad[4];
    Vec4 *points;
    char gap[0xc];
    unsigned short count;
} Path;

typedef struct {
    Path *path;
    char pad[0x14];
    float target_x, target_z;
    float side_x, side_y, side_z;
    char gap[0x10];
    unsigned char point;
} State;

typedef struct {
    char pad[0x30];
    Vec4 position;
    char gap[0x14];
    State *state;
} Object;

int func_1622E0(Object *object)
{
    State *state = object->state;
    Path *path = state->path;
    Vec4 delta;
    float magnitude_sq;
    float scale;

    ++state->point;
    if (state->point >= path->count)
        return 0;
    state->target_x = path->points[state->point].x;
    state->target_z = path->points[state->point].z;

    delta.y = 0.0f;
    delta.x = state->target_x - object->position.x;
    delta.z = state->target_z - object->position.z;
    magnitude_sq = delta.x * delta.x + delta.z * delta.z;
    if (!(magnitude_sq < 2.384185791015625e-7f)) {
        scale = 1.0f / __builtin_sqrtf(magnitude_sq);
        delta.x *= scale;
        delta.z *= scale;
    }

    state->side_y = 0.0f;
    state->side_x = delta.z;
    state->side_z = -delta.x;
    return 1;
}

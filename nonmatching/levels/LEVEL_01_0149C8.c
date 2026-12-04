/* USA LEVEL_01.REL:0x0149C8. pinned links 992 of 1164 bytes.
 * 286 differing words, first at +0x0. No matching credit.
 * Trace the wrapper's incoming progress pointer and reconstruct endpoint selection before retrying.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} PathPoint;

typedef struct {
    char reserved[4];
    const PathPoint *points;
    char reserved_08[12];
    unsigned short point_count;
} Path;

extern float sqrtf(float);

static __inline__ const PathPoint *adjacent_point(const Path *path,
                                                 unsigned char index, int forward)
{
    int next;

    if (forward) {
        next = index + 1;
        if (next >= path->point_count) {
            next = 0;
        }
    } else {
        next = index - 1;
        if (next < 0) {
            next = path->point_count - 1;
        }
    }
    return path->points + next;
}

static __inline__ float length_sq(float x, float y, float z)
{
    return x * x + y * y + z * z;
}

int func_0149C8(Vec3 *position, const Path *path, unsigned char *index,
                int forward, Vec3 *direction, float *progress, float distance)
{
    const PathPoint *current = path->points + *index;
    const PathPoint *next = adjacent_point(path, *index, forward);
    float segment_sq = length_sq(next->x - current->x, next->y - current->y,
                                 next->z - current->z);
    float offset_sq = length_sq(current->x - position->x, current->y - position->y,
                                current->z - position->z);
    Vec3 step;
    float step_sq;
    float scale;

    if (progress != 0) {
        float fraction = sqrtf(offset_sq / segment_sq);
        *progress = (float)*index;
        if (forward) {
            *progress += fraction;
        } else {
            *progress += 1.0f - fraction;
        }
        *progress /= (float)(path->point_count - 1);
    }

    if (segment_sq <= offset_sq) {
        position->x = next->x;
        position->y = next->y;
        position->z = next->z;
        if (forward) {
            ++*index;
            if (*index >= path->point_count) {
                *index = 0;
            }
        } else if (*index == 0) {
            *index = path->point_count - 1;
        } else {
            --*index;
        }
        next = adjacent_point(path, *index, forward);
        current = path->points + *index;
    }

    step.x = next->x - current->x;
    step.y = next->y - current->y;
    step.z = next->z - current->z;
    step_sq = length_sq(step.x, step.y, step.z);
    if (!(step_sq < 0x1p-22f)) {
        scale = distance / sqrtf(step_sq);
        step.x *= scale;
        step.y *= scale;
        step.z *= scale;
    }
    position->x += step.x;
    position->y += step.y;
    position->z += step.z;

    if (direction != 0) {
        step_sq = length_sq(step.x, step.y, step.z);
        if (!(step_sq < 0x1p-22f)) {
            scale = 1.0f / sqrtf(step_sq);
            direction->z = scale * step.z;
            direction->x = scale * step.x;
            direction->y = scale * step.y;
        }
    }

    return forward ? *index == path->point_count - 1 : *index == 0;
}

/* RAC5 role
 * Symbol: func_11B748
 * Name: ClipRayToOrientedBox
 * Kind: descriptive
 * Subsystem: Collision / Ray against box
 * Confidence: high
 * Behavior: Projects the offset from the ray origin to the box center on the
 *   three box axes and clips the parameter interval from 0 to the given limit
 *   against each pair of faces, with a tolerance of 0.00001. When the interval
 *   becomes empty it returns 0 and leaves the output unchanged. Otherwise it
 *   stores the entry parameter and returns 1.
 * Evidence: The accepted caller at LEVEL_01 offset 0x11BFC8 projects a
 *   direction on the same three axes and passes it as the motion argument
 *   together with extents and a limit. The arithmetic is the usual slab test;
 *   the unit of the limit is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x11B748, LEVEL_02.REL + 0x121A90,
 *   LEVEL_03.REL + 0x119950 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x11B748 */
typedef struct {
    float x, y, z;
} Vec3;

#define MISS \
    { \
        hit = 0; \
        goto done; \
    }

/* The leaving clip of the last slab has no later reader, so it is passed separately. */
#define CLIP_SLAB(CENTER, SPEED, WIDTH, LEAVE) \
    { \
        float near_edge = (CENTER) - (WIDTH); \
        float far_edge = (CENTER) + (WIDTH); \
        if (0.0f < (SPEED)) { \
            if ((SPEED) * latest < near_edge - 0.00001f) \
                MISS \
            if ((SPEED) * earliest < near_edge - 0.00001f) \
                earliest = near_edge / (SPEED); \
            if (far_edge + 0.00001f < (SPEED) * earliest) \
                MISS \
            LEAVE \
        } else { \
            if ((SPEED) * earliest < near_edge - 0.00001f) \
                MISS \
            if ((SPEED) * latest < near_edge - 0.00001f) \
                latest = near_edge / (SPEED); \
            if (far_edge + 0.00001f < (SPEED) * latest) \
                MISS \
            if (far_edge + 0.00001f < (SPEED) * earliest) \
                earliest = far_edge / (SPEED); \
        } \
    }

#define CLIP_LATEST(SPEED) \
    if (far_edge + 0.00001f < (SPEED) * latest) \
        latest = far_edge / (SPEED);

int func_11B748(float *out, const Vec3 *origin, const Vec3 *motion, const Vec3 *center, const Vec3 *extent,
                const Vec3 *axis_x, const Vec3 *axis_y, const Vec3 *axis_z, float limit)
{
    Vec3 d;
    float earliest;
    float latest;
    int hit;

    d.x = center->x - origin->x;
    d.y = center->y - origin->y;
    d.z = center->z - origin->z;
    earliest = 0.0f;
    latest = limit;
    CLIP_SLAB(d.x * axis_x->x + d.y * axis_x->y + d.z * axis_x->z, motion->x, extent->x, CLIP_LATEST(motion->x))
    CLIP_SLAB(d.x * axis_y->x + d.y * axis_y->y + d.z * axis_y->z, motion->y, extent->y, CLIP_LATEST(motion->y))
    CLIP_SLAB(d.x * axis_z->x + d.y * axis_z->y + d.z * axis_z->z, motion->z, extent->z, )
    *out = earliest;
    hit = 1;
done:
    return hit;
}

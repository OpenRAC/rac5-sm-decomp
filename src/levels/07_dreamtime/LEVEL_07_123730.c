/* RAC5 role
 * Symbol: func_123730
 * Name: FindBoxEntryTime
 * Kind: descriptive
 * Subsystem: Collision / Swept box test
 * Confidence: high
 * Behavior: Finds the first time in (0, limit) at which a point with the
 *   given start, velocity and acceleration lies inside the axis-aligned box
 *   given by its center and half extents. The time interval is clipped in turn
 *   against the x, z and y ranges, which can leave one or two intervals; the
 *   earliest valid positive entry time is stored and 1 is returned, otherwise
 *   0.
 * Evidence: func_123378 clips one interval against a lower and an upper
 *   bound of a linear plus quadratic expression and returns how many
 *   sub-intervals remain; an empty result removes the interval from the list.
 *   The callers were not reviewed.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x123730; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x123730 */
typedef struct {
    float enter, leave;
} Interval;

extern int func_123378(float *range, float a, float b, float c, float d);

static __inline__ int ClipIntervals(Interval *list, int count, float speed, float accel, float low, float high)
{
    int i = 0;
    int parts;

    while (i != count) {
        parts = func_123378(&list[i].enter, speed, accel, low, high);
        if (parts == 0) {
            if (count == 1)
                return 0;
            list[i] = list[count - 1];
            count--;
        } else if (parts == 2) {
            return 2;
        } else {
            i++;
        }
    }
    return count;
}

int func_123730(float *time, const float *start, const float *speed, const float *accel,
                const float *center, const float *extent, float limit)
{
    Interval list[4];
    int count;
    int second;
    float dx = center[0] - start[0];
    float dy = center[1] - start[1];
    float dz = center[2] - start[2];
    float low_x = dx - extent[0];
    float low_y = dy - extent[1];
    float low_z = dz - extent[2];
    float high_x = dx + extent[0];
    float high_y = dy + extent[1];
    float high_z = dz + extent[2];

    float speed_x = speed[0];
    float speed_y = speed[1];
    float speed_z = speed[2];
    float accel_x = accel[0];
    float accel_y = accel[1];
    float accel_z = accel[2];

    list[0].enter = 0.0f;
    list[0].leave = limit;
    count = ClipIntervals(list, 1, speed_x, accel_x, low_x, high_x);
    if (count == 0)
        return 0;
    count = ClipIntervals(list, count, speed_z, accel_z, low_z, high_z);
    if (count == 0)
        return 0;
    count = ClipIntervals(list, count, speed_y, accel_y, low_y, high_y);
    if (count == 0)
        return 0;
    second = 0;
    if (count == 2) {
        if (list[1].enter < list[1].leave && 0.0f < list[1].enter)
            second = 1;
    }
    if (list[0].enter < list[0].leave && 0.0f < list[0].enter) {
        if (second && list[1].enter < list[0].enter)
            *time = list[1].enter;
        else
            *time = list[0].enter;
        return 1;
    }
    if (second) {
        *time = list[1].enter;
        return 1;
    }
    return 0;
}

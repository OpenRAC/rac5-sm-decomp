/* LEVEL_01.REL:0x00B1C0 finds the closest projected polygon edge, or an axial point inside it. */
typedef struct {
    float x, y, z;
} Vec3;

extern float fabsf(float);

float func_00B1C0(Vec3 *out, const Vec3 *vertices, int count, const Vec3 *normal, float plane_distance)
{
    float best_x = 0.0f;
    float best_y = 0.0f;
    float best_z = 0.0f;
    float best_dist = 10000.0f;
    int previous = count - 1;
    int side_count = 0;
    const Vec3 *base = vertices;
    int i;

    for (i = 0; i < count; i++, vertices++) {
        const Vec3 *a = &base[previous];
        const Vec3 *b = vertices;
        float dx = b->x - a->x;
        float dy = b->y - a->y;
        float length = -(dx * dx + dy * dy);
        float projection = dx * a->x + dy * a->y;

        if (a->y * b->x < a->x * b->y)
            side_count++;
        else
            side_count--;

        if (length < projection && projection < best_z) {
            float fraction = projection / length;
            float x = a->x + dx * fraction;
            float y = a->y + dy * fraction;
            float z = a->z + (b->z - a->z) * fraction;
            float distance = x * x + y * y;

            if (distance < best_dist) {
                best_dist = distance;
                best_x = x;
                best_y = y;
                best_z = z;
            }
        } else {
            float distance = a->x * a->x + a->y * a->y;

            if (distance < best_dist) {
                best_dist = distance;
                best_x = a->x;
                best_y = a->y;
                best_z = a->z;
            }
        }
        previous = i;
    }

    if (side_count == count || side_count == -count) {
        float z;
        float nz = normal->z;

        if (fabsf(nz) > 0.001f) {
            float high = base[0].z;
            float low = high;
            z = -plane_distance / nz;
            for (i = 1; i < count; i++) {
                float value = base[i].z;

                if (value < low)
                    low = value;
                else if (high < value)
                    high = value;
            }
            if (z < low)
                z = low;
            else if (high < z)
                z = high;
        } else {
            z = base[0].z;
            for (i = 1; i < count; i++) {
                if (base[i].z < z)
                    z = base[i].z;
            }
        }
        out->x = 0.0f;
        out->z = z;
        out->y = 0.0f;
        return out->x;
    }

    out->z = best_z;
    out->x = best_x;
    out->y = best_y;
    return best_dist;
}

/* USA REL, gnu-ee-trial-divpad -O2 -G0. 20 isolated placements.
 * Representative body 636/636 bytes, 146 differing words, first difference +0x4.
 * Remaining work
 * Recover the endpoint winding loop and last-best-coordinate lifetime together with the
 * division schedule.
 */

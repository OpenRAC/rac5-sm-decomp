/* LEVEL_01.REL:0x0152E8 finds a closest point along a sequence of segments. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    float field_c;
} Vertex;

typedef struct {
    char padding_00[4];
    const Vertex *vertices;
    char padding_08[12];
    unsigned short count;
} VertexSequence;

extern float func_120DB0(Vec3 *, const Vec3 *, const Vec3 *, const Vec3 *);

int func_0152E8(Vec3 *out, const VertexSequence *sequence, const Vec3 *query, const Vec3 *direction,
                 float *best_distance, int *best_index, float *fraction)
{
    const Vertex *vertices = sequence->vertices;
    int segments = sequence->count - 1;
    int previous_nonnegative = 0;
    int found = 0;
    int index = 0;
    int i;

    for (i = 0; i < segments; i++) {
        Vec3 point;
        Vec3 delta;
        float t = func_120DB0(&point, &vertices[i].position, &vertices[i + 1].position, query);

        if ((0.0f <= t && t <= 1.0f) ||
            (previous_nonnegative && t < 0.0f) ||
            (i == segments && 1.0f < t) ||
            (i == 0 && t < 0.0f)) {
            if (direction != 0) {
                delta.x = vertices[i + 1].position.x - vertices[i].position.x;
                delta.y = vertices[i + 1].position.y - vertices[i].position.y;
                delta.z = vertices[i + 1].position.z - vertices[i].position.z;
                if (delta.x * direction->x + delta.y * direction->y + delta.z * direction->z <= 0.0f)
                    continue;
            }

            delta.x = point.x - query->x;
            delta.y = point.y - query->y;
            delta.z = point.z - query->z;
            {
                float distance = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
                if (*best_distance < distance)
                    continue;
                *best_distance = distance;
                out->x = point.x;
                out->y = point.y;
                out->z = point.z;
                *fraction = t < 0.0f ? 0.0f : 1.0f < t ? 1.0f : t;
                index = i;
                found = 1;
            }
        }
        previous_nonnegative = 0.0f <= t;
    }

    if (found && best_index != 0)
        *best_index = index;
    return found;
}

/* USA REL, gnu-ee-trial-divpad -O2 -G0. 15 isolated placements.
 * Representative body 644/688 bytes, 170 differing words, first difference +0x4.
 * Remaining work
 * Trace the previous-direction live range and the value carried through the callback frame.
 */

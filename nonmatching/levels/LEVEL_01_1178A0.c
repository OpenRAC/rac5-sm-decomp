/* Find the first contact of a parabolic sphere sweep with a triangle. */
typedef struct {
    float x, y, z;
} Vec3;

typedef union {
    Vec3 vec;
    float components[3];
} Point;

typedef struct {
    Vec3 normal;
    float offset;
} Plane;

typedef struct {
    unsigned short index[3];
    Plane surface;
    Plane sides[3];
} Face;

extern float sqrtf(float value);
extern int func_11F078(float *hit_time, const Vec3 *position, const Vec3 *velocity,
                       const Vec3 *acceleration, const Vec3 *normal, float max_time,
                       float offset);
extern int func_11F2A0(float max_time, float radius, float *hit_time,
                       float *position, float *velocity, float *acceleration, float *center);
extern int func_11FC08(float *hit_time, float *hit_height, const Vec3 *position,
                       const Vec3 *velocity, const Vec3 *acceleration, const Vec3 *center,
                       const Vec3 *axis, float max_time, float radius);

static inline float dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

int func_1178A0(float *hit_time, Vec3 *contact, Point *position, Point *velocity,
                Point *acceleration, Point *clip_normal, const Face *face, Point *vertices,
                float radius, float max_time, float clip_offset)
{
    float plane_time, vertex_time, edge_time, edge_height;
    float squared_time, projection, best_time;
    Vec3 plane_center, best_contact;
    unsigned int outside, bit;
    int i, previous;

    if (!func_11F078(&plane_time, &position->vec, &velocity->vec, &acceleration->vec,
                     &face->surface.normal, max_time, face->surface.offset - radius))
        return 0;

    squared_time = plane_time * plane_time;
    plane_center.x = position->vec.x + velocity->vec.x * plane_time +
                     (acceleration->vec.x * 0.5f) * squared_time;
    plane_center.y = position->vec.y + velocity->vec.y * plane_time +
                     (acceleration->vec.y * 0.5f) * squared_time;
    plane_center.z = position->vec.z + velocity->vec.z * plane_time +
                     (acceleration->vec.z * 0.5f) * squared_time;
    if (dot(&face->sides[0].normal, &plane_center) + face->sides[0].offset <= 0.0f &&
        dot(&face->sides[1].normal, &plane_center) + face->sides[1].offset <= 0.0f &&
        dot(&face->sides[2].normal, &plane_center) + face->sides[2].offset <= 0.0f) {
        *hit_time = plane_time;
        contact->z = plane_center.z - face->surface.normal.z * radius;
        contact->x = plane_center.x - face->surface.normal.x * radius;
        contact->y = plane_center.y - face->surface.normal.y * radius;
        return 1;
    }

    outside = 0;
    bit = 1;
    for (i = 0; i < 3; i++) {
        projection = dot(&clip_normal->vec, &vertices[face->index[i]].vec) + clip_offset;
        if (projection < -radius)
            outside |= bit;
        bit <<= 1;
        if (radius < projection)
            outside |= bit;
        bit <<= 1;
    }

    best_time = 1e30f;
    for (i = 0; i < 3; i++) {
        Point *vertex;

        if ((outside >> (2 * i)) & 3)
            continue;
        vertex = &vertices[face->index[i]];
        if (func_11F2A0(max_time, radius, &vertex_time, position->components,
                        velocity->components, acceleration->components, vertex->components) &&
            vertex_time < best_time) {
            best_contact = vertex->vec;
            best_time = vertex_time;
        }
    }

    previous = 2;
    for (i = 0; i < 3; i++) {
        Vec3 edge, axis;
        const Vec3 *end, *start;
        float length, inv_length;

        if (!((outside >> (2 * i)) & (outside >> (2 * previous)) & 3)) {
            end = &vertices[face->index[i]].vec;
            start = &vertices[face->index[previous]].vec;
            edge.x = end->x - start->x;
            edge.y = end->y - start->y;
            edge.z = end->z - start->z;
            length = sqrtf(dot(&edge, &edge));
            inv_length = 1.0f / length;
            axis.x = inv_length * edge.x;
            axis.y = inv_length * edge.y;
            axis.z = inv_length * edge.z;

            if (func_11FC08(&edge_time, &edge_height, &position->vec, &velocity->vec,
                            &acceleration->vec, start, &axis, max_time, radius) &&
                0.0f <= edge_height && edge_height <= length && edge_time < best_time) {
                best_time = edge_time;
                best_contact.x = start->x + axis.x * edge_height;
                best_contact.y = start->y + axis.y * edge_height;
                best_contact.z = start->z + axis.z * edge_height;
            }
        }
        previous = i;
    }
    if (best_time == 1e30f)
        return 0;

    *hit_time = best_time;
    *contact = best_contact;
    return 1;
}

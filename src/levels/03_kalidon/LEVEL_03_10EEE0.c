/* RAC5 role
 * Symbol: func_10EEE0
 * Name: ClosestPointOnTriangleInSphere
 * Kind: descriptive
 * Subsystem: Collision / Geometry
 * Confidence: high
 * Behavior: Tests a sphere against a triangle and writes the closest
 *   triangle point when it lies inside the sphere. It first rejects the sphere
 *   by its distance to the triangle plane and to the three edge planes. When
 *   the centre projects inside the triangle the point is the projection on the
 *   plane. When it is outside one edge the point is on that edge or at one of
 *   its ends, and when it is outside two edges it is their common corner;
 *   these cases also compare the squared distance with the squared radius.
 *   Returns 1 when a point was written.
 * Evidence: The face record holds three vertex indices, its own plane and
 *   three edge planes of four floats each. D_002305D8 gives the next edge for
 *   each edge index. Callers pass a hit position, a face, the vertex array and
 *   a sphere centre with its radius.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x10EEE0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x10EEE0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 normal;
    float d;
} Plane;

typedef struct {
    unsigned short vertices_00[3];
    unsigned short pad_06;
    Plane plane_08;
    Plane edges_18[3];
} Face;

typedef struct {
    int index[3];
} NextEdge;

extern const NextEdge D_002305D8;

static __inline__ float PlaneDistance(const Plane *plane, const Vec3 *p)
{
    return plane->normal.x * p->x + plane->normal.y * p->y + plane->normal.z * p->z + plane->d;
}

static __inline__ void Scale(Vec3 *d, const Vec3 *v, float k)
{
    d->x = k * v->x;
    d->y = k * v->y;
    d->z = k * v->z;
}

static __inline__ void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float dx;
    float dy;
    float dz;

    dx = a->x - b->x;
    dy = a->y - b->y;
    dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}

int func_10EEE0(Vec3 *out, const Face *face, const Vec3 *vertices, const Vec3 *center, float radius)
{
    float sides[3];
    Vec3 point;
    float distance;
    int first;
    int second;

    distance = PlaneDistance(&face->plane_08, center);
    if (distance > radius) {
        return 0;
    }
    if (distance < -radius) {
        return 0;
    }
    first = -1;
    second = -1;
    sides[0] = PlaneDistance(&face->edges_18[0], center);
    if (sides[0] > 0.0f) {
        if (sides[0] > radius) {
            return 0;
        }
        first = 0;
    }
    sides[1] = PlaneDistance(&face->edges_18[1], center);
    if (sides[1] > 0.0f) {
        if (sides[1] > radius) {
            return 0;
        }
        if (first == -1) {
            first = 1;
        } else {
            second = 1;
        }
    }
    if (second < 0) {
        sides[2] = PlaneDistance(&face->edges_18[2], center);
        if (sides[2] > 0.0f) {
            if (sides[2] > radius) {
                return 0;
            }
            if (first == -1) {
                first = 2;
            } else {
                second = 2;
            }
        }
    }
    if (first < 0) {
        Scale(&point, &face->plane_08.normal, distance);
        Sub(out, center, &point);
        return 1;
    }
    if (second < 0) {
        Vec3 closest;
        NextEdge next;
        int edge;

        Scale(&point, &face->edges_18[first].normal, -sides[first]);
        Add(&point, &point, center);
        next = D_002305D8;
        edge = next.index[first];
        if (PlaneDistance(&face->edges_18[edge], &point) >= 0.0f) {
            closest = vertices[face->vertices_00[edge]];
        } else {
            edge = next.index[edge];
            if (PlaneDistance(&face->edges_18[edge], &point) >= 0.0f) {
                closest = vertices[face->vertices_00[first]];
            } else {
                Scale(&closest, &face->plane_08.normal, -distance);
                Add(&closest, &closest, &point);
            }
        }
        if (DistanceSquared(&closest, center) <= radius * radius) {
            *out = closest;
            return 1;
        }
        return 0;
    } else {
        const Vec3 *vertex;
        int corner;

        if (second == 1) {
            corner = 1;
        } else if (first == 0) {
            corner = 0;
        } else {
            corner = 2;
        }
        vertex = &vertices[face->vertices_00[corner]];
        if (DistanceSquared(vertex, center) <= radius * radius) {
            *out = *vertex;
            return 1;
        }
        return 0;
    }
}

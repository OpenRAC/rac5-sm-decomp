/* RAC5 role
 * Symbol: func_1123C8
 * Name: PushSphereOutOfCollision
 * Kind: descriptive
 * Subsystem: Collision / Sphere
 * Confidence: high
 * Behavior: Moves a sphere out of the level collision. It returns -1 when
 *   the box of the sphere lies outside the collision grid. Otherwise it walks
 *   every grid cell that the box covers and tests each face in the cell. When
 *   a face touches the sphere it stores the contact point for the caller, and
 *   moves the center along the contact direction, or along the face normal
 *   when the center lies on the face, until the sphere is 0.00001 away. It
 *   returns the number of the last face touched or -1.
 * Evidence: D_00206DA8 is the collision grid with its bounds, cell sizes,
 *   face counts and face lists. func_110D30 returns the point of a face that
 *   is closest to the sphere center when it lies inside the sphere.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1123C8; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1123C8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 center;
    float radius;
} Sphere;

typedef struct {
    unsigned short vertices[3];
    unsigned short pad06;
    Vec3 normal;
    float distance;
    char pad18[0x34];
} Face;

typedef struct {
    int x, y, z;
} Cell;

typedef struct {
    int value;
} Index;

typedef struct {
    int vertexCount;
    int faceCount;
    Vec3 *vertices;
    Face *faces;
    unsigned short *counts;
    unsigned short **lists;
    char pad18[4];
    Cell size;
    Vec3 step;
    Vec3 low;
    Vec3 high;
} Grid;

extern Grid *D_00206DA8;

extern float sqrtf(float x);
extern int func_110D30(const Face *face, const Sphere *sphere, Vec3 *point);

static __inline__ void Offset(Vec3 *d, float k, const Vec3 *s)
{
    d->x = k + s->x;
    d->y = k + s->y;
    d->z = k + s->z;
}

static __inline__ void Scale(Vec3 *d, const Vec3 *s, float k)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static __inline__ void Subtract(Vec3 *d, const Vec3 *s)
{
    d->x -= s->x;
    d->y -= s->y;
    d->z -= s->z;
}

static __inline__ void Add(Vec3 *d, const Vec3 *s)
{
    d->x += s->x;
    d->y += s->y;
    d->z += s->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ const Index *MinRef(const Index *a, const Index *b)
{
    return a->value < b->value ? a : b;
}

static __inline__ const Index *ClampRef(const Index *index, const Index *low, const Index *high)
{
    return index->value < low->value ? low : high->value < index->value ? high : index;
}

static __inline__ int LastCell(float offset, const float *step, const int *size)
{
    Index cell;
    Index last;

    cell.value = (int)(offset / *step);
    last.value = *size - 1;
    return MinRef(&cell, &last)->value;
}

static __inline__ int FirstCell(float offset, const float *step, const int *size)
{
    Index cell;
    Index first;
    Index last;

    cell.value = (int)(offset / *step);
    first.value = 0;
    last.value = *size - 1;
    return ClampRef(&cell, &first, &last)->value;
}

int func_1123C8(Sphere *sphere, Vec3 *hit)
{
    Vec3 low;
    Vec3 high;
    Vec3 point;
    int firstX, firstY, firstZ;
    int lastX, lastY, lastZ;
    int z, y, x;
    int touched;

    Offset(&low, -sphere->radius, &sphere->center);
    Offset(&high, sphere->radius, &sphere->center);
    if (high.x < D_00206DA8->low.x)
        return -1;
    if (high.y < D_00206DA8->low.y)
        return -1;
    if (high.z < D_00206DA8->low.z)
        return -1;
    if (low.x > D_00206DA8->high.x)
        return -1;
    if (low.y > D_00206DA8->high.y)
        return -1;
    if (low.z > D_00206DA8->high.z)
        return -1;
    Subtract(&high, &D_00206DA8->low);
    Subtract(&low, &D_00206DA8->low);
    lastX = LastCell(high.x, &D_00206DA8->step.x, &D_00206DA8->size.x);
    firstX = FirstCell(low.x, &D_00206DA8->step.x, &D_00206DA8->size.x);
    lastY = LastCell(high.y, &D_00206DA8->step.y, &D_00206DA8->size.y);
    firstY = FirstCell(low.y, &D_00206DA8->step.y, &D_00206DA8->size.y);
    lastZ = LastCell(high.z, &D_00206DA8->step.z, &D_00206DA8->size.z);
    firstZ = FirstCell(low.z, &D_00206DA8->step.z, &D_00206DA8->size.z);
    touched = -1;
    for (z = firstZ; z <= lastZ; z++) {
        for (y = firstY; y <= lastY; y++) {
            for (x = firstX; x <= lastX; x++) {
                int cell = D_00206DA8->size.x * D_00206DA8->size.y * z + D_00206DA8->size.x * y + x;
                unsigned short *list = D_00206DA8->lists[cell];
                int count = D_00206DA8->counts[cell];
                int i;

                for (i = 0; i < count; i++) {
                    Face *face = &D_00206DA8->faces[list[i]];
                    float length;

                    if (!func_110D30(face, sphere, &point))
                        continue;
                    touched = list[i];
                    if (hit)
                        *hit = point;
                    Subtract(&point, &sphere->center);
                    length = point.x * point.x + point.y * point.y + point.z * point.z;
                    if (length >= 1e-05f) {
                        float scale;

                        length = Sqrt(length);
                        scale = (length - sphere->radius - 1e-05f) / length;
                        point.x *= scale;
                        point.y *= scale;
                        point.z *= scale;
                    } else {
                        Scale(&point, &face->normal, sphere->radius + 1e-05f);
                    }
                    Add(&sphere->center, &point);
                }
            }
        }
    }
    return touched;
}

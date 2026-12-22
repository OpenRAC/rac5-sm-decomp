/* RAC5 role
 * Symbol: func_10CF68
 * Name: PushSphereOutOfTriangles
 * Kind: descriptive
 * Subsystem: Collision / Triangle grid
 * Confidence: high
 * Behavior: Visits the grid cells overlapped by a sphere and tests every
 *   listed triangle; for each one within the radius it moves the sphere center
 *   so that the sphere just touches the nearest point, or along the triangle
 *   normal by the full radius when the center lies on the triangle. Returns 1
 *   when any triangle was touched.
 * Evidence: func_10CC40 converts the box around the sphere to cell ranges
 *   and func_10A160 returns the nearest point of one 76-byte triangle. The
 *   center is changed in place, so later triangles see the moved sphere.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x10CF68; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x10CF68 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned short flags;
    unsigned short id;
} Tag;

typedef struct {
    char pad_00[8];
    Vec3 normal_08;
    char pad_14[0x34];
    Tag tag_48;
} Face;

typedef struct {
    char pad_00[8];
    Vec3 *verts_08;
    Face *faces_0C;
    unsigned short *counts_10;
    unsigned short **lists_14;
} Grid;

extern int func_10CC40(int *a, int *b, int *c, int *d, int *e, int *f, int *g, int *h, Grid *grid, Vec3 *mn, Vec3 *mx);
extern int func_10A160(Vec3 *out, Face *face, Vec3 *verts, Vec3 *center, float r);
extern float sqrtf(float x);

static __inline__ void Sub(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ float LengthSquared(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void AddScaled(Vec3 *d, Vec3 *a, float k)
{
    d->x += a->x * k;
    d->y += a->y * k;
    d->z += a->z * k;
}

int func_10CF68(Vec3 *center, Grid *grid, float r)
{
    Vec3 lo;
    Vec3 hi;
    Vec3 hit;
    Vec3 d;
    Vec3 *mn = &lo;
    int i0, i1, istep;
    int j0, j1, jstep;
    int k0, k1;
    int i, j, k;
    int n;
    int q;
    int found;
    float len2;
    float length;
    Face *faces;
    Vec3 *verts;
    unsigned short *counts;
    unsigned short **lists;
    unsigned short *list;
    Face *face;

    mn->x = center->x - r;
    mn->y = center->y - r;
    mn->z = center->z - r;
    hi.x = center->x + r;
    hi.y = center->y + r;
    hi.z = center->z + r;
    if (!func_10CC40(&i0, &i1, &istep, &j0, &j1, &jstep, &k0, &k1, grid, mn, &hi)) {
        return 0;
    }
    found = 0;
    faces = grid->faces_0C;
    verts = grid->verts_08;
    for (i = i0; i != i1; i += istep) {
        for (j = j0; j != j1; j += jstep) {
            counts = grid->counts_10 + (i + j);
            lists = grid->lists_14 + (i + j);
            for (k = k0; k != k1; k++) {
                n = counts[k];
                list = lists[k];
                for (q = 0; q < n; q++) {
                    face = &faces[list[q]];
                    if (func_10A160(&hit, face, verts, center, r)) {
                        Sub(&d, &hit, center);
                        found = 1;
                        len2 = LengthSquared(&d);
                        if (len2 > 1.0000001e-6f) {
                            length = 1.0f / sqrtf(len2);
                            AddScaled(center, &d, 1.0f - r * length);
                        } else {
                            AddScaled(center, &face->normal_08, r);
                        }
                    }
                }
            }
        }
    }
    return found;
}

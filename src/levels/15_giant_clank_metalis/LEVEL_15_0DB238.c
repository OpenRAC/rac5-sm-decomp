/* RAC5 role
 * Symbol: func_0DB238
 * Name: CastRayAgainstPosedMesh
 * Kind: descriptive
 * Subsystem: Collision / Mesh ray test
 * Confidence: high
 * Behavior: Builds a local matrix from the object matrix and two vectors,
 *   scales it by the inverse of the given scale, and transforms every mesh
 *   vertex with it into the caller buffer. It then searches the triangles for
 *   the closest hit under the given distance. On a hit it blends three source
 *   vertices with the three values at the direction pointer, rotates the
 *   result by the object matrix into the normal output, stores the distance
 *   multiplied by the scale, and returns the triangle; otherwise it returns
 *   null.
 * Evidence: func_0DB168 returns the closest hit triangle and updates the
 *   distance, func_0EAD10 transforms a vertex array by a 4x3 matrix, and
 *   func_0EABF0 applies a matrix to one vector. The mesh record supplies the
 *   vertex count, triangle count, vertices and 76-byte triangles. Why the hit
 *   weights share the pointer of the ray argument is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0DB238, LEVEL_21.REL + 0x0DB238; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0DB238 */
struct Tri {
    unsigned short i0, i1, i2;
    char pad[0x46];
};

struct Vec3 {
    float x, y, z;
};

typedef struct Mesh {
    int n;
    int count;
    struct Vec3 *v;
    struct Tri *tris;
} Mesh;

extern struct Tri *func_0DB168(float *out, void *a, struct Tri *tris, int count, struct Vec3 *verts, float best);
extern void func_0E2708(char *a0, char *a1, float *a2, float *a3);
extern void func_0EABF0(float *a0, float *a1, float *a2);
extern void func_0EAD10(struct Vec3 *out, float *m, struct Vec3 *v, int n);

static __inline__ void Scale(struct Vec3 *o, struct Vec3 *a, float s)
{
    o->x = a->x * s;
    o->y = a->y * s;
    o->z = a->z * s;
}

static __inline__ void Blend(float *o, struct Vec3 *a, struct Vec3 *b, struct Vec3 *c, float x, float y, float z)
{
    o[0] = a->x * x + b->x * y + c->x * z;
    o[1] = a->y * x + b->y * y + c->y * z;
    o[2] = a->z * x + b->z * y + c->z * z;
}

struct Tri *func_0DB238(float t, float scale, float *dir, float *out_t, float *normal, float *pa, float *pb, Mesh *mesh, char *mat, struct Vec3 *verts)
{
    struct Vec3 m[4];
    float ft;
    float inv;
    int i;
    struct Tri *r;
    struct Tri *tris;
    struct Vec3 *v;
    int n;
    int count;

    inv = 1.0f / scale;
    n = mesh->n;
    count = mesh->count;
    v = mesh->v;
    tris = mesh->tris;
    ft = t;
    func_0E2708((char *)m, mat, pa, pb);
    for (i = 0; i < 4; i++) {
        Scale(&m[i], &m[i], inv);
    }
    func_0EAD10(verts, (float *)m, v, n);
    ft = ft * inv;
    r = func_0DB168(&ft, dir, tris, count, verts, ft);
    if (r != 0) {
        Blend(normal, &v[r->i0], &v[r->i1], &v[r->i2], dir[0], dir[1], dir[2]);
        func_0EABF0(normal, (float *)mat, normal);
        *out_t = ft * scale;
    }
    return r;
}

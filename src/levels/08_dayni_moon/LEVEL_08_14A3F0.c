/* RAC5 role
 * Symbol: func_14A3F0
 * Name: SpawnOrientedEffects
 * Kind: descriptive
 * Subsystem: Effects / Spawning
 * Confidence: medium
 * Behavior: Returns 0 when the shared effect entry is not available. Builds
 *   a matrix at the point from a surface normal, the given one or a default
 *   one, and from the unit direction to the position stored in the camera
 *   record. Creates up to four objects with it, limited by the free places
 *   left in a pool, stores them in the pool, returns the address of the first
 *   through the third argument and the count as the result.
 * Evidence: func_14A6B8 caches the entry, func_138D90 builds two
 *   perpendicular vectors, func_14B308 creates one object and the pool keeps
 *   its count in bytes 0x24 to 0x26. The kind of effect and the condition
 *   tested by func_025720 are not known; reading D_002843D0 as the camera is
 *   inferred from its use elsewhere.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x14A3F0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x14A3F0 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    Vec4 row[4];
} Matrix;

typedef struct Surface {
    Vec3 normal;
    unsigned short flags;
} Surface;

typedef struct Pool {
    int slots[9];
    unsigned char used;
    unsigned char size;
    unsigned char last;
} Pool;

typedef struct Root {
    char pad_00[0x58];
    Pool *pool;
} Root;

typedef struct Camera {
    char pad_00[0x30];
    Vec3 pos;
} Camera;

extern Camera D_002843D0;
extern Root *D_0024FFC4;
extern Vec3 D_00261B08;

extern float sqrtf(float x);
extern long long func_14A6B8(void);
extern void func_138D90(float *out1, float *out2, float *v, float *u);
extern int func_025720(int a, int b);
extern int func_14B308(Matrix *m, int a, int b, unsigned char index);

static __inline__ void Sub3(float *out, Vec3 *a, Vec3 *b)
{
    out[0] = a->x - b->x;
    out[1] = a->y - b->y;
    out[2] = a->z - b->z;
}

static __inline__ void Normalize3(float *v)
{
    float lenSq;
    float inv;

    lenSq = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (!(lenSq < 2.3841858e-07f)) {
        inv = 1.0f / sqrtf(lenSq);
        v[0] = v[0] * inv;
        v[1] = v[1] * inv;
        v[2] = v[2] * inv;
    }
}

static __inline__ void SetRow(Matrix *m, int i, Vec3 *a)
{
    Vec4 *out = &m->row[i];

    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ unsigned int *MinRef(unsigned int *a, unsigned int *b)
{
    return *a < *b ? a : b;
}

int func_14A3F0(Vec3 *pos, Surface *surface, int **out)
{
    Matrix m;
    float dir[3];
    unsigned int most;
    unsigned int room;
    Pool *pool;
    Camera *camera;
    unsigned int count;
    unsigned int i;
    int fresh;

    if (func_14A6B8() == 0)
        return 0;
    camera = &D_002843D0;
    pool = D_0024FFC4->pool;
    Sub3(dir, &camera->pos, pos);
    Normalize3(dir);
    if (surface->flags & 4) {
        func_138D90(&m.row[0].x, &m.row[2].x, &surface->normal.x, dir);
        SetRow(&m, 1, &surface->normal);
    } else {
        func_138D90(&m.row[0].x, &m.row[2].x, &D_00261B08.x, dir);
        SetRow(&m, 1, &D_00261B08);
    }
    m.row[3].x = pos->x;
    m.row[3].y = pos->y;
    m.row[3].z = pos->z;
    m.row[0].w = 0.0f;
    m.row[1].w = 0.0f;
    m.row[2].w = 0.0f;
    m.row[3].w = 1.0f;
    fresh = 0;
    if (func_025720(5, -1) != 0)
        fresh = pool->last == 0;
    most = 4;
    room = pool->size - pool->used;
    count = *MinRef(&most, &room);
    *out = &pool->slots[pool->used];
    for (i = 0; i < count; i++) {
        pool->slots[pool->used] = func_14B308(&m, (surface->flags >> 2) & 1, fresh, i);
        pool->used++;
    }
    if (fresh != 0)
        pool->last = count;
    return count;
}

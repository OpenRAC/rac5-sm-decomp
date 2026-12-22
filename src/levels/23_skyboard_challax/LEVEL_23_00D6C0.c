/* RAC5 role
 * Symbol: func_00D6C0
 * Name: PlaceOrbitMatrix
 * Kind: descriptive
 * Subsystem: Camera / Orbit
 * Confidence: medium
 * Behavior: Builds a matrix that looks at a raised point from an orbit
 *   around it. It sets the fourth values of the rows, gets the orbit offset
 *   from two angles and two weights, turns the front row toward the point at
 *   the given height above the origin, completes the other two rows, and
 *   finally adds the target position to the offset. Returns nothing.
 * Evidence: func_001BF0 turns two angles and two weights into a vector,
 *   func_118060 completes a basis from a front vector and the guide vector
 *   D_001EB008. The matrix layout follows from the writes at 0xC, 0x1C, 0x2C
 *   and 0x3C. The use for a camera is inferred from these steps, and the first
 *   call of sqrtf has no use: its result is dropped.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x00D6C0; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x00D6C0 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Row {
    Vec3 v;
    float w;
} Row;

typedef struct Matrix {
    Row right;
    Row up;
    Row front;
    Row position;
} Matrix;

extern const Vec3 D_001EB008;

extern float sqrtf(float x);
extern void func_001BF0(float *out, float a, float b, float c, float d);
extern void func_118060(Vec3 *right, Vec3 *up, const Vec3 *front, const Vec3 *guide);

static inline void Negate(Vec3 *out, const Vec3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Scale(Vec3 *out, const Vec3 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static inline void Normalize(Vec3 *out, const Vec3 *v)
{
    Scale(out, v, 1.0f / sqrtf(Dot(v, v)));
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void SetFront(Matrix *m, const Vec3 *front, const Vec3 *guide)
{
    Vec3 *out;

    func_118060(&m->right.v, &m->up.v, front, guide);
    out = &m->front.v;
    out->x = front->x;
    out->y = front->y;
    out->z = front->z;
}

static inline void SetOrbit(Vec3 *out, float a, float b, float c, float d)
{
    func_001BF0(&out->x, a, b, c, d);
}

void func_00D6C0(Matrix *m, const Vec3 *target, float a, float b, float c, float d, float height)
{
    Vec3 direction;

    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->front.w = 0.0f;
    m->position.w = 1.0f;
    SetOrbit(&m->position.v, a, b, c, d);
    Negate(&direction, &m->position.v);
    direction.y += height;
    sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
    Normalize(&m->front.v, &direction);
    SetFront(m, &m->front.v, &D_001EB008);
    Add(&m->position.v, &m->position.v, target);
}

/* RAC5 role
 * Symbol: func_008558
 * Name: GetRemainingPathLength
 * Kind: descriptive
 * Subsystem: Camera / Pose path
 * Confidence: high
 * Behavior: Returns the length of the path between a running pose blend and
 *   the last pose of a ring of 128 recorded poses. It works on local copies of
 *   the blend, so the blend itself is not changed: it adds the length of each
 *   remaining step of the current segment, then starts the next pair of poses
 *   with a step count taken from their distance times the speed, until the
 *   last recorded pose is reached.
 * Evidence: The caller passes the camera blend, the pose ring, the first
 *   index and the count, and compares the result with a filtered distance.
 *   Each step is measured by func_11EEC8 and func_002188, which place a point
 *   from the rotation, two angles and a distance of the pose, plus the
 *   movement of the pose position; func_008128 blends the two poses.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x008558; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x008558 */
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float q[4];
    Vec3 p;
    float yaw;
    float pitch;
    float distance;
    float pad[2];
} Pose;

typedef union {
    Pose pose;
    u128 quad[3];
} PoseData;

typedef struct {
    Vec3 from;
    Vec3 to;
    char pad18[8];
    PoseData start;
    PoseData cur;
    Vec3 prev;
    Vec3 next;
    Vec3 step;
    float lengthA4;
    float length;
    float time;
    float rate;
    int count;
} Blend;

extern Vec3 D_00206D58;

extern float sqrtf(float x);
extern float *func_11EEC8(float *m, float *q);
extern void func_002188(float angle_a, float angle_b, float length, Vec3 *out, float *matrix, Vec3 *base);
extern void func_008128(Pose *out, float t, Pose *a, Pose *b);

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void CopyPose(PoseData *d, const PoseData *s)
{
    d->quad[0] = s->quad[0];
    d->quad[1] = s->quad[1];
    d->quad[2] = s->quad[2];
}

static __inline__ void Place(Vec3 *out, Pose *p)
{
    float m[16];

    func_11EEC8(m, p->q);
    func_002188(p->yaw, p->pitch, p->distance, out, m, &p->p);
}

static __inline__ void Offset(Vec3 *out, Pose *p)
{
    float m[16];

    func_11EEC8(m, p->q);
    func_002188(p->yaw, p->pitch, p->distance, out, m, &D_00206D58);
}

static __inline__ float PoseDistance(Pose *a, Pose *b)
{
    Vec3 from;
    Vec3 to;

    Offset(&from, a);
    Offset(&to, b);
    {
        Vec3 path;
        Vec3 move;

        Sub(&path, &to, &from);
        Sub(&move, &b->p, &a->p);
        Add(&path, &path, &move);
        return Length(&path);
    }
}

static __inline__ void Step(const Vec3 *next, const Vec3 *prev)
{
    Vec3 step;

    Sub(&step, next, prev);
}

float func_008558(Blend *s, PoseData *ring, int first, int count, float speed)
{
    int last;
    int index;
    PoseData *a;
    PoseData *b;
    Vec3 from;
    Vec3 to;
    Vec3 prev;
    Vec3 next;
    PoseData start;
    PoseData cur;
    float length;
    float part;
    float time;
    float rate;
    int steps;

    last = first + count - 1;
    index = first;
    a = &ring[index];
    b = &ring[(index + 1) & 0x7F];
    from = s->from;
    to = s->to;
    prev = s->prev;
    next = s->next;
    part = s->length;
    time = s->time;
    rate = s->rate;
    steps = s->count;
    start.quad[0] = s->start.quad[0];
    start.quad[1] = s->start.quad[1];
    start.quad[2] = s->start.quad[2];
    cur.quad[0] = s->cur.quad[0];
    cur.quad[1] = s->cur.quad[1];
    cur.quad[2] = s->cur.quad[2];
    length = 0.0f;
    for (;;) {
        length += part;
        while (--steps != 0) {
            time += rate;
            prev = next;
            CopyPose(&start, &cur);
            func_008128(&cur.pose, time + rate, &a->pose, &b->pose);
            Place(&next, &cur.pose);
            Step(&next, &prev);
            part = PoseDistance(&start.pose, &cur.pose);
            length += part;
        }
        if (++index == last)
            break;
        a = &ring[index & 0x7F];
        b = &ring[(index + 1) & 0x7F];
        from = to;
        Place(&to, &b->pose);
        steps = (int)(PoseDistance(&a->pose, &b->pose) * speed) + 1;
        time = 0.0f;
        rate = 1.0f / (float)steps;
        prev = from;
        CopyPose(&start, a);
        func_008128(&cur.pose, rate, &a->pose, &b->pose);
        Place(&next, &cur.pose);
        {
            Vec3 step;

            Sub(&step, &next, &prev);
            part = PoseDistance(&start.pose, &cur.pose);
        }
    }
    return length;
}

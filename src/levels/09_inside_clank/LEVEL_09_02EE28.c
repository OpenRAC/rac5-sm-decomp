/* RAC5 role
 * Symbol: func_02EE28
 * Name: MoveAlongCorridorPath
 * Kind: descriptive
 * Subsystem: Path / Corridor movement
 * Confidence: medium
 * Behavior: Moves an actor by one step inside a corridor path. When the step
 *   reaches the clamped path point, the actor is set on that point, unless no
 *   ground lies below it. Otherwise the step is added and the ground is tested
 *   with the given radius. Without ground the old position returns, and a
 *   small drop starts a fall when the path allows it. With ground the wall
 *   direction is normalized, the path script runs, the actor turns, and a jump
 *   is tried when the path allows it. Returns 0 to 4 as the result code.
 * Evidence: func_02E7C8 clamps the segment to the corridor wall, func_014520
 *   tests the ground, func_013878 turns the actor with two damped springs and
 *   func_02FB50 tries the jump. The path record holds the state at +0x29 and
 *   the jump permission at +0x2A.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x02EE28; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x02EE28 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Actor {
    char pad_00[0x30];
    Vec4 pos;
} Actor;

typedef struct Path {
    float x;
    float z;
    float vx;
    float vz;
    void *volume;
    void *wall;
    void *script;
    char pad_1C[8];
    float fall;
    unsigned char b28;
    unsigned char state;
    unsigned char canJump;
} Path;

typedef struct Tuning {
    char pad_00[0xC];
    float turn;
    char pad_10[0x10];
    float jump;
    float drop;
} Tuning;

extern float sqrtf(float x);
extern int func_02E7C8(Path *path, float *out, Vec4 *pos);
extern int func_081270(void *volume, Vec4 *pos);
extern int func_014520(Vec4 *pos, float *out, int mode, float radius);
extern void func_02FB30(Path *path, Vec4 *dir, Vec4 *pos, float *hit);
extern void func_013878(Actor *a, float *vx, float *vz, Vec4 *target, float *k);
extern int func_02FB50(Path *path, Vec4 *pos, Vec4 *dir, Tuning *t, unsigned int flags);

static __inline__ void Copy4(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ void Add3(Vec4 *d, const float *s)
{
    d->x += s[0];
    d->y += s[1];
    d->z += s[2];
}

static __inline__ float Len2(float x, float z)
{
    return sqrtf(x * x + z * z);
}

static __inline__ int InVolume(Path *path, Vec4 *pos, int check)
{
    int r = 1;

    if (check && path->volume != 0) {
        r = func_081270(path->volume, pos);
    }
    return r;
}

static __inline__ void SetPos(Vec4 *d, const float *s)
{
    d->x = s[0];
    d->z = s[1];
}

static __inline__ void RunScript(Path *path, Vec4 *dir, Vec4 *pos, float *hit, unsigned int flags)
{
    if (path->script != 0 && !(flags & 2)) {
        func_02FB30(path, dir, pos, hit);
    }
}

static __inline__ void Turn(Path *path, Actor *a, Vec4 *dir, Tuning *t)
{
    func_013878(a, &path->vx, &path->vz, dir, &t->turn);
}

int func_02EE28(Path *path, Actor *a, float *delta, Tuning *t, unsigned int flags, float radius)
{
    float hit[4];
    Vec4 dir;
    float len;
    float step;
    float inv;
    int passed;
    Vec4 *pos;

    pos = &a->pos;
    passed = func_02E7C8(path, hit, pos);
    dir.x = hit[0] - pos->x;
    dir.y = 0.0f;
    dir.z = hit[1] - pos->z;
    len = Len2(dir.x, dir.z);
    step = Len2(delta[0], delta[2]);
    if (passed && len <= step + 0.15f) {
        float back[2];

        back[0] = pos->x;
        back[1] = pos->z;
        pos->x = path->x;
        pos->z = path->z;
        InVolume(path, pos, !(flags & 1));
        if (path->state != 3) {
            if (func_014520(&a->pos, 0, 1, 0.2f) == 0) {
                SetPos(&a->pos, back);
            }
        }
        return 0;
    } else {
        Vec4 old;
        float ground;
        int inside;

        Copy4(&old, &a->pos);
        Add3(&a->pos, delta);
        inside = InVolume(path, &a->pos, !(flags & 1));
        if (path->state != 3 && func_014520(&a->pos, &ground, 1, radius) == 0) {
            float h;

            Copy4(&a->pos, &old);
            h = a->pos.y - ground;
            if (path->canJump && h > 0.0f && h < t->drop) {
                path->fall = 0.0f;
                path->state = 1;
                return 4;
            }
            return 2;
        }
        inv = 1.0f / len;
        dir.x *= inv;
        dir.y *= inv;
        dir.z *= inv;
        RunScript(path, &dir, &a->pos, hit, flags);
        Turn(path, a, &dir, t);
        if (!inside) {
            return 2;
        }
        if (path->canJump && t->jump > 0.0f) {
            return func_02FB50(path, &a->pos, &dir, t, flags);
        }
        return 1;
    }
}

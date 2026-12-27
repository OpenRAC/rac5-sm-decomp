/* RAC5 role
 * Symbol: func_1C1F80
 * Name: UpdateRiderSteering
 * Kind: descriptive
 * Subsystem: Skyboard / Path riders
 * Confidence: medium
 * Behavior: Per-frame steering of an object that rides along a path. Finds
 *   the nearest path point and keeps the furthest index reached, probes the
 *   ground every second frame, and reads the lane, jump and reach hints stored
 *   on the path points. At intervals of 150 it sets a boost from the gap to
 *   another racer, lowered by two counters. It then changes between four ride
 *   modes from the height, the distance to the path and the pending jump, and
 *   puts the rider two points ahead when it has not moved four units within 90
 *   frames.
 * Evidence: func_0152D0 returns the nearest point, index and parameter of a
 *   path, func_0202D8 probes the ground below, and func_1C5670 stores the mode
 *   byte. The race lookups func_1342A8 and func_1342C8 return zero in this
 *   level, so the meaning of the gap is inferred from the tables in the course
 *   record.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1C34E0
 */

/* LEVEL_03.REL:0x1C34E0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float width;
    float kind;
    float reach;
} Hint;

typedef struct {
    Vec3 position;
    Hint *hint;
} PathPoint;

typedef struct {
    char pad00[4];
    PathPoint *points;
    char pad08[0xC];
    unsigned short count;
    unsigned char values;
} Path;

typedef struct {
    Path *path;
    void *race;
    char pad08[8];
    float gaps[4];
    float boosts[4];
} Course;

typedef struct {
    Vec3 normal;
    char pad0C[0x14];
} Surface;

typedef struct {
    Vec3 velocity;
    char pad0C[0x1C];
    float boost;
    char pad2C[0x1C];
    Vec3 anchor;
    char pad54[4];
    Vec3 nearest;
    char pad64[4];
    int node;
    int checked;
    char pad70[4];
    unsigned char lane;
    unsigned char jump;
    char pad76[2];
    float along;
    int racer;
    int rival;
    float progress;
    float rival_progress;
    Vec3 up;
    Vec3 delta;
    float height;
    float probe_timer;
    float boost_timer;
    float air_timer;
    float reach;
    char padB8[0x14];
    float clearance;
    char padD0[8];
    float stuck_timer;
    Vec3 last_position;
    char padE8[0x1D];
    unsigned char mode;
} RiderState;

typedef struct {
    Vec4 forward;
    Vec4 up;
    Vec4 side;
    Vec3 position;
    float pad3C;
    char pad40[0x14];
    Course *course;
    RiderState *state;
    char pad5C[8];
    unsigned int flags;
} Rider;

typedef struct {
    unsigned short mode;
} GameMode;

extern int D_0020CFFC;
extern Vec3 D_00230D88;
extern GameMode D_002500C8;

extern float sqrtf(float x);
extern int func_0152D0(Vec3 *out, Path *path, Vec3 *query, Vec3 *direction, float *distance, int *index, float *along);
extern int func_0202D8(float depth, float *height, Surface *surface, Vec3 *from, int mask, int flags);
extern int func_060C30(void);
extern unsigned int func_12CF00(void);
extern int func_12D438(int slot, int level);
extern int func_12D4D8(int slot, int level);
extern int func_134168(float distance, Vec3 *out, Path *path, int *index, float *along, int wrap);
extern int func_1342A8(void *race);
extern int func_1342C0(void *race, unsigned char racer);
extern float func_1342C8(void *race, unsigned char racer);
extern void func_1C5670(Rider *rider, unsigned char from, unsigned char to);
extern double func_202F70(double a, double b);
extern int func_203500(double a, double b);
extern unsigned int func_203908(float value);
extern double func_2039D0(float value);

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Distance(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return Sqrt(x * x + y * y + z * z);
}

static __inline__ double Abs(double value)
{
    if (func_203500(value, 0.0) < 0)
        value = func_202F70(0.0, value);
    return value;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *b < *a ? b : a;
}

static __inline__ const unsigned int *Clamp(const unsigned int *value, const unsigned int *low, const unsigned int *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}

static __inline__ unsigned int ClampValue(unsigned int value, unsigned int low, unsigned int high)
{
    return *Clamp(&value, &low, &high);
}

static __inline__ void SetMode(Rider *rider, unsigned char mode)
{
    func_1C5670(rider, rider->state->mode, mode);
}

static __inline__ unsigned int GetKind(Path *path, int index)
{
    Hint *hint = path->points[index].hint;

    if (hint == 0)
        return 0;
    return func_203908(hint->kind);
}

static __inline__ int CanLand(Rider *rider, RiderState *state)
{
    int landed = 0;
    float distance = Distance(&rider->position, &state->nearest);
    float far = 4.0f;
    float near;

    if (distance <= *Min(&state->reach, &far) && state->height < 5.0f) {
        landed = 1;
    } else {
        near = 0.35f;
        if (state->height < *Min(&state->reach, &near))
            landed = 1;
    }
    return landed;
}

static __inline__ void FindJump(RiderState *state, Path *path)
{
    if (path && path->values >= 2 && state->jump == 0) {
        int found = 0;

        while (!found && state->checked != state->node) {
            int index = (state->checked + 1) % path->count;
            unsigned int kind = GetKind(path, index);

            if (kind == 6 || kind == 7) {
                state->jump = kind;
                found = 1;
            }
            state->checked = index;
        }
    }
}

static __inline__ void FindLane(RiderState *state, Path *path)
{
    if (path && path->values >= 2 && state->node < path->count) {
        Hint *hint = path->points[state->node].hint;

        if (hint) {
            unsigned int kind = func_203908(hint->kind);

            if (kind == 4)
                state->lane = 0;
            else if (kind >= 1 && kind <= 4)
                state->lane = kind;
        }
    }
}

static __inline__ void FindReach(RiderState *state, Path *path)
{
    if (path && state->node < path->count) {
        Hint *hint = path->points[state->node].hint;

        if (hint && path->values >= 3 && hint->reach != 0.0f) {
            state->reach = func_203908(hint->reach);
            if (state->reach <= 0.0f)
                state->reach = 20.0f;
        }
    }
}

static __inline__ void Bounce(RiderState *state)
{
    if (state->velocity.y < 0.0f)
        state->velocity.y = 0.24f;
    else
        state->velocity.y += 0.24f;
}

void func_1C1F80(Rider *rider)
{
    Course *course = rider->course;
    RiderState *state = rider->state;
    Path *path;
    float distance;
    int index;
    float along;

    if (course == 0)
        return;
    if (state == 0)
        return;
    path = course->path;
    distance = 6400.0f;
    if (!func_0152D0(&state->nearest, path, &rider->position, 0, &distance, &index, &along))
        return;
    if (index == 0 || index > state->node || (index == state->node && along > state->along)) {
        if (index == 0)
            state->checked = -1;
        state->node = index;
        state->along = along;
    } else {
        index = state->node;
        along = state->along;
    }
    if (!func_134168(10.0f, &state->anchor, path, &index, &along, 1))
        Copy(&state->anchor, &rider->position);
    Subtract(&state->delta, &state->anchor, &rider->position);
    if (state->probe_timer > 0.0f) {
        state->probe_timer -= 1.0f;
    } else {
        float height;
        Vec3 from;
        Surface surface;

        state->probe_timer = 2.0f;
        Copy(&from, &rider->position);
        from.y += 0.6f;
        if (func_0202D8(5.6f, &height, &surface, &from, 0x78, 0)) {
            state->height = height - state->clearance;
            if (state->mode == 0)
                Copy(&state->up, &surface.normal);
            else
                Copy(&state->up, &D_00230D88);
        } else {
            state->height = 10000.0f;
            Copy(&state->up, &D_00230D88);
        }
    }
    state->rival = func_1342A8(course->race);
    state->progress = func_1342C8(course->race, state->racer);
    state->rival_progress = func_1342C8(course->race, state->rival);
    FindJump(state, path);
    FindLane(state, path);
    FindReach(state, path);
    if (state->boost_timer > 0.0f)
        state->boost_timer -= 1.0f;
    if (state->boost_timer <= 0.0f) {
        float gap;
        float limit;
        float boost;
        int i;

        state->boost_timer = 0.0f;
        gap = state->progress - state->rival_progress;
        boost = 0.0f;
        limit = 0.0f;
        if (D_002500C8.mode != 5) {
            for (i = 0; i < 4; i++) {
                if (func_203500(Abs(func_2039D0(course->gaps[i])), Abs(func_2039D0(limit))) >= 0) {
                    if ((course->gaps[i] < 0.0f && gap < course->gaps[i]) || (course->gaps[i] > 0.0f && course->gaps[i] < gap)) {
                        limit = course->gaps[i];
                        boost = course->boosts[i];
                    }
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (course->boosts[i] < boost) {
                    limit = 1.0f;
                    boost = course->boosts[i];
                }
            }
        }
        if (D_0020CFFC >= 0) {
            state->boost = 0.0f;
        } else if (limit != 0.0f) {
            state->boost = boost;
            if (boost > 0.0f) {
                if (func_1342C0(course->race, state->racer))
                    state->boost *= 0.6f;
            }
        }
        if (func_12CF00() == 0 || func_12CF00() == 1) {
            unsigned int count;
            unsigned int lead;
            unsigned int low2;
            unsigned int high2;

            count = ClampValue(func_060C30(), 0, 5);
            state->boost -= count * 0.08f / 5.0f;
            lead = func_12D438(-1, 0xFF) - func_12D4D8(-1, 0xFF);
            low2 = 0;
            high2 = 2;
            lead = *Clamp(&lead, &low2, &high2);
            state->boost -= lead * (0.083333336f * STEP) * 0.5f;
        }
        state->boost_timer = 125.0f;
    }
    switch (state->mode) {
    case 0:
        if (Distance(&rider->position, &state->nearest) > state->reach || state->height > 5.0f) {
            SetMode(rider, 2);
        } else if (state->jump == 6) {
            state->jump = 0;
            SetMode(rider, 1);
            Bounce(state);
        } else if (state->jump == 7) {
            state->jump = 0;
            SetMode(rider, 2);
            Bounce(state);
            state->air_timer = 25.0f;
        } else if (state->height > 0.35f) {
            SetMode(rider, 1);
        }
        break;
    case 1:
        if (Distance(&rider->position, &state->nearest) > state->reach || state->height > 5.0f) {
            SetMode(rider, 2);
        } else if (state->jump == 7) {
            state->jump = 0;
            SetMode(rider, 2);
            state->air_timer = 25.0f;
        } else if (state->height < 0.35f && state->velocity.y <= 0.0f) {
            SetMode(rider, 0);
        }
        break;
    case 2:
        if (state->air_timer <= 0.0f) {
            unsigned char landed = CanLand(rider, state);

            if (landed) {
                SetMode(rider, 1);
                break;
            }
        }
        if (state->jump == 6 && state->height <= 0.35f) {
            state->jump = 0;
            Bounce(state);
        } else if (state->jump == 7) {
            state->jump = 0;
            state->air_timer = 25.0f;
        }
        break;
    case 3:
        if (state->jump == 0)
            SetMode(rider, 2);
        break;
    }
    if (state->stuck_timer <= 0.0f) {
        state->stuck_timer = 75.0f;
        if (!(rider->flags & 0x200)) {
            if (Distance(&rider->position, &state->last_position) < 4.0f) {
                Copy(&rider->position, &path->points[(state->node + 2) % path->count].position);
                state->node = (state->node + 2) % path->count;
                SetMode(rider, 2);
            }
        }
        Copy(&state->last_position, &rider->position);
    }
}

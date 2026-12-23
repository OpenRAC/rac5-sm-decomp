/* RAC5 role
 * Symbol: func_041500
 * Name: UpdateLedgeGrabSubstates
 * Kind: descriptive
 * Subsystem: Player / Ledge grab
 * Confidence: high
 * Behavior: Runs the current substate of a ledge grab: pull in to the wall,
 *   hang, shuffle to either side, wait for the climb animation, and jump off.
 *   It reads the pad to choose the next substate and stops a shuffle where the
 *   ledge ends or something blocks the way. Afterwards it tests a sphere
 *   against the wall in front, smooths the sideways speed, moves the player
 *   along the ledge and leaves the grab when the ledge object has lost its
 *   active flag.
 * Evidence: The switch runs on the state halfword at 0x108; func_041280
 *   checks the pad actions, func_041340 gives the ledge end position and
 *   func_041420 the side positions, func_01B958 and func_01BED8 query the
 *   world. The same function in OpenRAC/rac-sac-decomp is named
 *   LEDGEGRAB_UpdateSubstates. The object behind the last pointer is known
 *   only by its flag word.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x041500, LEVEL_21.REL + 0x041500; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x041500 */
typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct CollSurfaceInfo {
    char pad_00[0x14];
    int type;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct LineSegment {
    VEC3 start;                     /* 0x00 */
    VEC3 end;                       /* 0x0C */
    VEC3 delta;                     /* 0x18 */
} LineSegment;

typedef struct Moby {
    char pad_00[0x48];
    char *mixer;                    /* 0x48 */
} Moby;

typedef struct PadInput {
    char pad_00[0x18];
    unsigned int buttons;           /* 0x18 */
    float stickX;                   /* 0x1C */
    float stickY;                   /* 0x20 */
} PadInput;

typedef struct Ledge {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
} Ledge;

typedef struct RATCHET {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xC0 - 0x3C];
    PadInput pad;                   /* 0xC0 */
    char pad_E4[0x102 - 0xE4];
    unsigned short nextState;       /* 0x102 */
    char pad_104[4];
    unsigned short substate;        /* 0x108 */
    char pad_10A[0x120 - 0x10A];
    float field_120;                /* 0x120 */
    char pad_124[0x138 - 0x124];
    float field_138;                /* 0x138 */
    char pad_13C[0x168 - 0x13C];
    int jumpPhase;                  /* 0x168 */
    char pad_16C[0x1B8 - 0x16C];
    float field_1B8;                /* 0x1B8 */
    char pad_1BC[0x200 - 0x1BC];
    VEC4 rotation;                  /* 0x200 */
    VEC4 targetRotation;            /* 0x210 */
    char pad_220[0x2F4 - 0x220];
    VEC3 up;                        /* 0x2F4 */
    char pad_300[0x59C - 0x300];
    Moby *moby;                     /* 0x59C */
    char pad_5A0[0xBCC - 0x5A0];
    VEC4 startRotation;             /* 0xBCC */
    VEC4 wallDir;                   /* 0xBDC */
    char pad_BEC[0x10];
    VEC4 sideDir;                   /* 0xBFC */
    unsigned int nextSubstate;      /* 0xC0C */
    float startHeight;              /* 0xC10 */
    float endHeight;                /* 0xC14 */
    float duration;                 /* 0xC18 */
    float time;                     /* 0xC1C */
    char pad_C20[4];
    float pullSpeed;                /* 0xC24 */
    char pad_C28[4];
    float slideSpeed;               /* 0xC2C */
    float slideTarget;              /* 0xC30 */
    float slideAccel;               /* 0xC34 */
    float accel;                    /* 0xC38 */
    float decel;                    /* 0xC3C */
    float maxSpeed;                 /* 0xC40 */
    Ledge *ledge;                   /* 0xC44 */
} RATCHET;

extern float D_00177884;
extern float D_001625D0;
extern float D_001625CC;
extern float D_001625C8;
extern float D_00143F04;

extern float sqrtf(float x);
extern int func_061888(Moby *moby, int check_loop);
extern float func_061860(Moby *moby);
extern int func_06D288(char *mixer);
extern int func_041280(RATCHET *self, unsigned int buttons);
extern void func_041340(RATCHET *self, int left, VEC4 *out);
extern void func_041420(RATCHET *self, int left, VEC3 *start, VEC3 *end);
extern void func_041308(RATCHET *self);
extern int func_01B958(float endY, float *dist, CollSurfaceInfo *info, const VEC3 *start, int mask, int flags);
extern int func_01BED8(const LineSegment *segment, float *t, CollSurfaceInfo *info);
extern float func_01B0D8(VEC3 *out, CollSurfaceInfo *info, const VEC3 *center, float radius, int mask, int a, int b);
extern void func_03C478(RATCHET *self, float gravity);
extern void func_03C4A8(RATCHET *self);
extern void func_03B4B0(RATCHET *self, float yOffset, float radius, float jumpRadius, int mask, int flags);
extern void func_03AF30(RATCHET *self);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float k)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void SetLength(VEC3 *out, const VEC3 *in, float length)
{
    float k = length / sqrtf(LengthSquared(in));

    Scale(out, in, k);
}

static __inline__ void AddScaled(VEC3 *pos, const VEC3 *dir, float k)
{
    VEC3 step;

    Scale(&step, dir, k);
    Add(pos, pos, &step);
}

static __inline__ void SetSideAndHeight(VEC3 *out, float side, float height)
{
    out->x = out->z = side;
    out->y = height;
}

static __inline__ void SetVertical(LineSegment *segment, float height)
{
    float side = 0.0f;

    Copy(&segment->end, &segment->start);
    segment->end.y += height;
    SetSideAndHeight(&segment->delta, side, height);
}

static __inline__ const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ void Spring(float *value, float *rate, float target, float stiffness, float damping, float limit)
{
    int steps = (int)(D_00143F04 * 59.998802185058594f);
    int most = 2;
    int count = *Min(&steps, &most);
    int i;
    float next;

    for (i = 0; i < count; i++) {
        next = (target - *value) * stiffness - *rate * damping;
        *rate = next;
        if (next > limit)
            *rate = limit;
        else if (next < -limit)
            *rate = -limit;
        *value += *rate;
    }
}

void func_041500(RATCHET *self)
{
    PadInput *pad = &self->pad;
    float x;

    self->slideTarget = 0.0f;
    switch (self->substate) {
    case 1: {
        VEC4 *rotation;
        float t;

        if (self->time < self->duration)
            AddScaled(&self->pos, (VEC3 *)&self->wallDir, self->pullSpeed);
        self->time += 1.0f;
        t = self->time / self->duration;
        if (t > 1.0f)
            t = 1.0f;
        self->pos.y = Lerp(self->startHeight, self->endHeight, t);
        rotation = &self->rotation;
        rotation->x = Lerp(self->startRotation.x, self->wallDir.x, t);
        rotation->y = Lerp(self->startRotation.y, self->wallDir.y, t);
        rotation->z = Lerp(self->startRotation.z, self->wallDir.z, t);
        if (func_061888(self->moby, 0)) {
            self->pos.y = self->endHeight;
            self->nextSubstate = 2;
            Copy4(&self->targetRotation, rotation);
        }
        if (t < 1.0f)
            break;
    }
    case 2:
        if (func_041280(self, pad->buttons))
            break;
        x = pad->stickX;
        if (!(__builtin_fabsf(pad->stickY) > 0.9f)) {
            if (x < 0.0f)
                self->nextSubstate = 3;
            else if (x > 0.0f)
                self->nextSubstate = 4;
            if (self->nextSubstate != 2) {
                VEC4 end;
                CollSurfaceInfo info;
                float dist;

                func_041340(self, x < 0.0f, &end);
                if (!(unsigned char)func_01B958(end.y - D_00177884, &dist, &info, (VEC3 *)&end, 0x78, 0) || dist > 0.15f)
                    self->nextSubstate = 2;
            }
        }
        break;
    case 3:
    case 4:
        if (func_041280(self, pad->buttons))
            break;
        x = pad->stickX;
        if (__builtin_fabsf(pad->stickY) > 0.9f) {
            self->nextSubstate = 2;
        } else {
            if ((self->substate == 3 && x >= 0.0f) || (self->substate == 4 && x <= 0.0f)) {
                self->nextSubstate = 2;
            } else {
                VEC4 end;
                CollSurfaceInfo info;
                LineSegment segment;
                float dist;
                float t;
                float animTime;

                func_041340(self, self->substate == 3, &end);
                if (!(unsigned char)func_01B958(end.y - D_00177884, &dist, &info, (VEC3 *)&end, 0x78, 0) || dist > 0.15f) {
                    self->nextSubstate = 2;
                    break;
                }
                Copy(&segment.start, (VEC3 *)&end);
                SetVertical(&segment, 2.0f);
                if (func_01BED8(&segment, &t, 0)) {
                    self->nextSubstate = 2;
                    break;
                }
                func_041420(self, self->substate == 3, &segment.start, &segment.end);
                Sub(&segment.delta, &segment.end, &segment.start);
                if (func_01BED8(&segment, &t, 0)) {
                    VEC3 push;
                    float length;

                    Sub(&push, &segment.start, &segment.end);
                    length = Length(&push);
                    SetLength(&push, &push, length - length * t);
                    Add(&self->pos, &self->pos, &push);
                }
                animTime = func_061860(self->moby);
                if (animTime > 0.2f && animTime < 0.3f) {
                    if (self->substate == 3)
                        self->slideTarget = -0.030000001f;
                    else
                        self->slideTarget = 0.030000001f;
                }
            }
        }
        break;
    case 5:
        if (!func_06D288(self->moby->mixer) && func_061860(self->moby) > 1.0f / 15.0f)
            self->nextSubstate = 6;
        break;
    case 6:
        func_03C478(self, self->field_120 + self->field_138);
        func_03C4A8(self);
        func_041308(self);
        func_03AF30(self);
        if (func_061888(self->moby, 0) || self->jumpPhase == 2)
            self->nextState = 4;
        func_03B4B0(self, D_001625CC, D_001625C8, D_001625D0, 0x68, 0);
        return;
    }

    {
        VEC4 center;
        VEC3 raise;
        VEC3 back;
        VEC3 hit;
        CollSurfaceInfo info;
        VEC3 move;
        float dist;

        Copy((VEC3 *)&center, &self->pos);
        Scale(&raise, &self->up, 0.75f);
        Add((VEC3 *)&center, (VEC3 *)&center, &raise);
        center.w = 0.6f;
        Scale(&back, &self->forward, -0.1f);
        Add((VEC3 *)&center, (VEC3 *)&center, &back);
        dist = func_01B0D8(&hit, &info, (VEC3 *)&center, center.w, 0x68, 0, 0);
        if (__builtin_fabsf(dist - center.w) > 0.0001f && info.type == 2) {
            self->jumpPhase = 2;
            self->nextState = 4;
            self->field_1B8 = 0.0f;
        }
        Spring(&self->slideSpeed, &self->slideAccel, self->slideTarget, self->accel, self->decel, self->maxSpeed);
        Scale(&move, (VEC3 *)&self->sideDir, self->slideSpeed);
        Add(&self->pos, &self->pos, &move);
        if (self->ledge && !(self->ledge->flags & 1))
            self->nextState = 4;
    }
}

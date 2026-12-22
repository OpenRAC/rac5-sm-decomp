/* RAC5 role
 * Symbol: func_13E3B8
 * Name: AirRaceSentry::activate
 * Kind: descriptive
 * Subsystem: Air race / Sentry
 * Confidence: high
 * Behavior: Activate callback of the AirRaceSentry class. It returns -1 when
 *   the sentry does not belong to the current channel, and 0 when its draw
 *   buffer cannot be allocated or its parameters name no marker. Otherwise it
 *   keeps one 0x1200-byte buffer per sentry, turns the marker reference into
 *   an address, copies the marker and sentry positions, and converts period
 *   and shift from seconds to frames, with the shift wrapped into the period
 *   to get the first delay. The reach is taken from the length of the forward
 *   vector. Finally it builds the direction from marker to sentry and a normal
 *   at right angles to it and to the world up vector, in one of two ways, and
 *   starts mode 1 or 2.
 * Evidence: The class callback table names the function
 *   AirRaceSentry::activate. func_101F18 is MEM_memalign with a file name
 *   string and line 275, func_17DFA8 tests one bit of a mask, and func_13EBB8
 *   is the mode switch of the same class. Buffers are kept in D_001DA984 by
 *   the sentry's index.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x13E3B8; one complete USA placement
 */

/* LEVEL_23.REL:0x13E3B8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Obj Obj;

typedef struct {
    char pad00[0xC];
    Obj *objects;
} Class;

typedef struct {
    char pad00[0x34];
    Vec3 pos;
} Marker;

typedef struct {
    Marker *marker;
    float period;
    float shift;
    unsigned char fixedDirection;
    unsigned char channel;
} Params;

typedef struct {
    Vec3 marker;
    Vec3 origin;
    Vec3 normal;
    Vec3 direction;
    char pad30[0x60];
    void *buffer;
    int f94;
    float radius;
    unsigned char f9C;
    char pad9D[3];
    int fA0;
    float fA4;
    float delay;
    char padAC[4];
    float diameterSq;
    int fB4;
} State;

struct Obj {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[4];
    Vec3 pos;
    char pad3C[4];
    Class *class;
    char pad44[1];
    unsigned char mode;
    char pad46[0xE];
    Params *params;
    State *state;
    char pad5C[0x24];
};

extern void **D_001DA984;
extern char *D_001DA194;
extern char D_001EFC58[];
extern const Vec3 D_001EB008;

extern float sqrtf(float x);
extern int func_17DFA8(unsigned int channel);
extern void *func_101F18(unsigned int align, unsigned int size, int type, char *file, unsigned int line);
extern void func_13EBB8(Obj *obj, int previous, int mode);

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Cross(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static inline float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void Normalize(Vec3 *v)
{
    float len;
    float inv;

    len = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len < 2.3841858e-7f)
        return;
    len = sqrtf(len);
    inv = 1.0f / len;
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

static inline int Relocate(Marker **link)
{
    if (*link == 0)
        return 0;
    *link = (Marker *)(D_001DA194 + (int)*link);
    return 1;
}

static inline float Wrap(float *v, float low, float high)
{
    float x = *v;

    if (x < low)
        x = *v = high - (low - x);
    else if (x > high)
        x = *v = low + (x - high);
    return x;
}

int func_13E3B8(Obj *self)
{
    Params *params = self->params;
    State *state = self->state;
    void **slot;

    if (!func_17DFA8(params->channel))
        return -1;
    slot = &D_001DA984[self - self->class->objects];
    if (*slot == 0) {
        state->buffer = func_101F18(16, 0x1200, 0, D_001EFC58, 0x113);
        *slot = state->buffer;
    } else {
        state->buffer = *slot;
    }
    if (state->buffer == 0)
        return 0;
    if (!Relocate(&params->marker))
        return 0;
    Copy(&state->marker, &params->marker->pos);
    Copy(&state->origin, &self->pos);
    state->fA0 = 0;
    state->fA4 = 0.0f;
    params->shift *= 30.0f;
    params->period *= 30.0f;
    Wrap(&params->shift, 0.0f, params->period);
    state->delay = params->shift > 0.0f ? params->period - params->shift : 9.0f;
    state->f94 = 0;
    state->f9C = 0;
    state->radius = Length(&self->forward);
    state->diameterSq = (state->radius * 2.0f) * (state->radius * 2.0f);
    if (params->fixedDirection) {
        Vec3 toMarker;
        Vec3 side;

        Sub(&toMarker, &state->marker, &self->pos);
        Normalize(&toMarker);
        Cross(&side, &toMarker, &D_001EB008);
        Cross(&state->normal, &side, &toMarker);
        Normalize(&state->normal);
        Sub(&state->direction, &state->origin, &state->marker);
        func_13EBB8(self, self->mode, 1);
    } else {
        Sub(&state->direction, &state->origin, &state->marker);
        Normalize(&state->direction);
        Cross(&state->normal, &state->direction, &D_001EB008);
        func_13EBB8(self, self->mode, 2);
    }
    state->fB4 = 0;
    return 1;
}

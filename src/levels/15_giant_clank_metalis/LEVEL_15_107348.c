/* RAC5 role
 * Symbol: func_107348
 * Name: UpdateReturningPart
 * Kind: inferred
 * Subsystem: Giant Clank / Thrown part
 * Confidence: medium
 * Behavior: Per-frame update of a part that travels along a path. It
 *   advances the time by a fixed step; at the end of the path it places the
 *   part exactly at the end point and switches to state 2 through the leave
 *   and enter callbacks. Before that it places the part with an eased fraction
 *   of the path. Once the fade value becomes positive it starts the effect of
 *   the class preset and a sound, if the listener is in range, a single time,
 *   and lowers the alpha. Finally it rebuilds the part's combined, translated
 *   and scaled transforms.
 * Evidence: D_0016FD68 holds the state callbacks per class as in LEVEL_15
 *   0x107DF0. func_12B2C0 plays sound 15 with the range of the group table
 *   D_002F2FE0, func_0FCE88 queues the effect with func_0FD140, and
 *   func_0EC3A0 multiplies the transforms. Which part of the character moves
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x107348, LEVEL_21.REL + 0x107348; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x107348 */
typedef struct Part Part;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    void (*first)(Part *);
    void (*second)(Part *);
    void (*enter)(Part *);
    void (*leave)(Part *);
    char pad10[0xC];
} StateCallbacks;

typedef struct {
    StateCallbacks *states;
    char pad04[4];
} ClassCallbacks;

typedef struct {
    int class_index;
    char pad04[0xBC];
    char preset[1];
} Config;

struct Part {
    char pad00[4];
    int state;
    char pad08[4];
    float time;
    float step;
    float accel;
    float decel;
    float scale;
    Vec3 path;
    unsigned char landed;
    char pad2D[3];
    float fade_start;
    float fade_rate;
    char pad38[4];
    float position[9];
    Vec3 origin;
    float rotation[12];
    float transform[9];
    Vec3 point;
    float translated[12];
    float scaled[12];
    char effects[0x110];
    Vec3 start;
    char pad248[0x18];
    float size;
    char pad264[0x1CC];
    Config *config;
    char pad434[0x148];
    float alpha;
    char pad580[0x10];
    int voice;
};

typedef struct {
    char pad00[0x30];
    Vec3 pos;
} Listener;

typedef struct {
    char pad00[0x10];
    float range;
} SoundGroup;

typedef struct {
    char pad00[8];
    float pitch;
    float inner;
    float outer;
    char pad14[0x14];
    float volume;
} SoundInfo;

extern ClassCallbacks D_0016FD68[];
extern Listener D_00177D78;
extern SoundGroup D_002F2FE0[];
extern SoundInfo D_0015D5C8[];
extern char D_002ECBA8[];
extern float D_0016FC58[3];
extern float D_002ED9A8;

extern void func_0FD140(void *out, void *entry, float weight);
extern char *func_0FCE88(void *queue, int handler, float weight);
extern void func_0FD100(char *handle, char *preset);
extern void func_12B488(int *slot, int id);
extern void *func_12B2C0(int sound, SoundGroup *group, Vec3 *pos, int *out, float inner, float outer, float volume, float pitch);
extern void func_104920(Part *part, void *p);
extern void func_104A40(void *part);
extern void func_0EC3A0(float *out, float *a, float *b);
extern void func_0ECE10(int flag, float *m, float x, float y, float z);
extern void func_0EC9F8(float *out, void *unused, const float *in, float x, float y, float z);
extern void func_0ECD00(float *out, void *unused, const float *in, float x, float y, float z);

static __inline__ StateCallbacks *GetCallbacks(Part *s, int i)
{
    return &D_0016FD68[s->config->class_index].states[i];
}

static __inline__ void SetState(Part *s, int n)
{
    if (GetCallbacks(s, s->state)->leave)
        GetCallbacks(s, s->state)->leave(s);
    s->state = n;
    if (GetCallbacks(s, n)->enter)
        GetCallbacks(s, n)->enter(s);
}

static __inline__ void Add(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void MulAdd(Vec3 *out, Vec3 *a, Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ float Ease(float t, float accel, float decel, float scale)
{
    float x = t * scale;
    float rest = scale - x;

    if (accel * scale <= rest)
        return x + x;
    return 1.0f - (1.0f - t) * decel * rest;
}

static __inline__ void PlayNear(int id, Vec3 *b, int *out)
{
    if (out && *out)
        func_12B488(out, id);
    {
        Listener *g = &D_00177D78;
        Vec3 *a = &g->pos;
        SoundGroup *group = &D_002F2FE0[id];
        float dx = g->pos.x - b->x;
        float dy = a->y - b->y;
        float dz = a->z - b->z;
        float d = dx * dx + dy * dy + dz * dz;

        if (!(group->range < d)) {
            SoundInfo *info = &D_0015D5C8[id];

            func_12B2C0(id, group, b, out, info->inner, info->outer, info->volume, info->pitch);
        }
    }
}

void func_107348(Part *part)
{
    Config *config = part->config;
    float t = part->time + part->step;
    float fade;
    float size;

    if (1.0f <= t) {
        Add(&part->origin, &part->start, &part->path);
        SetState(part, 2);
        return;
    }
    part->time = t;
    MulAdd(&part->origin, &part->start, &part->path, Ease(t, part->accel, part->decel, part->scale));
    fade = t * part->fade_rate + part->fade_start;
    if (0.0f <= fade) {
        if (!part->landed) {
            part->landed = 1;
            func_0FD100(func_0FCE88(part->effects, (int)func_0FD140, 0.095238097012043f), config->preset);
            PlayNear(15, &part->point, &part->voice);
        }
        func_104920(part, D_002ECBA8);
        part->alpha = 1.0f - fade;
    }
    func_104A40(part);
    func_0EC3A0(part->transform, part->rotation, part->position);
    size = part->size;
    func_0ECE10(0, part->transform, size, size, size);
    func_0EC9F8(part->translated, 0, part->transform, D_0016FC58[0], D_0016FC58[1], D_0016FC58[2]);
    size = D_002ED9A8;
    func_0ECD00(part->scaled, 0, part->translated, size, size, size);
}

/* RAC5 role
 * Symbol: func_10ADB8
 * Name: SpawnShotFromRequest
 * Kind: descriptive
 * Subsystem: Weapons / Giant Clank shots
 * Confidence: medium
 * Behavior: Creates one element of the stream D_002EF910 from a request and
 *   returns when none is free. It samples a start position and a direction
 *   from the request's emitter at the fraction step / steps, picks a random
 *   size in the given range, builds the start pose, copies two values of the
 *   shot type, runs the init hook of every registered mode, then sets up the
 *   ring, the scaled pose, the effect, the trail and the light. Finally it
 *   plays sound 0x15 when the listener is near and calls the enter hook of the
 *   mode chosen by the shot type.
 * Evidence: func_080558 takes the element, func_0FFB58 samples the emitter,
 *   func_12B2C0 plays the sound through the tables D_002F2FE0 and D_0015D5C8,
 *   and the hooks are 0x1C-byte records listed at D_0016FF50. The callers of
 *   this function are not known, so that the element is a shot is inferred
 *   from its emitter and hooks.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x10ADB8, LEVEL_21.REL + 0x10ADB8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x10ADB8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Quat;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} Basis;

typedef struct {
    Basis basis;
    Vec3 position;
} Pose;

typedef struct {
    int id;
    float value_04;
    float value_08;
    char pad_0C[0x58];
    Vec3 offset;
} Config;

struct Emitter;

typedef struct {
    struct Emitter *emitter;
    float low;
    float high;
} Range;

typedef struct {
    int w00;
    unsigned int flags;
    unsigned short kind;
    char pad_0A[2];
    int step;
    int steps;
    char pad_14[4];
    Vec3 origin;
    char pad_24[4];
    float scale;
    Range *range;
    Config *config;
} Request;

typedef struct {
    int first;
    int second;
    int third;
} Counters;

typedef struct {
    int w00;
    int mode;
    char pad_08[0x3C];
    Vec3 offset_44;
    char pad_50[4];
    Pose pose_54;
    Pose pose_84;
    Quat rotation_B4;
    Vec3 position_C4;
    unsigned char b_D0;
    unsigned char b_D1;
    unsigned short kind_D2;
    char ring_D4[0x110];
    Vec3 start_1E4;
    char pad_1F0[0xC];
    Vec3 origin_1FC;
    char pad_208[0x10];
    float size_218;
    float scale_21C;
    float value_220;
    float value_224;
    float value_228;
    int w_22C;
    Config *config_230;
    void *table_234;
    char effect_238[0x68];
    Counters counters_2A0;
    char trail_2AC[0x8C];
    char light_338[0xAC];
    void *voice_3E4;
} Shot;

typedef struct {
    void (*init)(Shot *shot);
    void *w04;
    void (*enter)(Shot *shot);
    char pad_0C[0x10];
} Hook;

typedef struct {
    Hook *begin;
    int count;
} HookList;

typedef struct {
    char pad_00[0x10];
    float range;
} SoundGroup;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Listener;

typedef struct {
    char pad_00[8];
    float pitch;
    float inner;
    float outer;
    char pad_14[0x14];
    float volume;
} SoundInfo;

struct Stream;

extern struct Stream D_002EF910;
extern Basis D_002F3D68;
extern int D_0016FF58[];
extern char D_0016FF60[];
extern HookList D_0016FF50;
extern Vec3 D_0016FF10;
extern char D_0015C808[];
extern char D_002EFA00[];
extern char D_002EFA20[];
extern Listener D_00177D78;
extern SoundGroup D_002F2FE0[];
extern SoundInfo D_0015D5C8[];

extern int rand(void);
extern int func_080558(int *granted, struct Stream *stream, int count);
extern void func_0FFB58(Vec3 *position, Vec3 *direction, struct Emitter *emitter, float t);
extern void func_0EBEC0(Vec3 *right, Vec3 *up, Vec3 *forward);
extern void func_0E8A98(void *rotation, void *basis);
extern void func_0EA938(Vec3 *out, Basis *basis, Vec3 *in);
extern void func_0E98E8(Pose *pose);
extern void func_0FCF28(char *ring);
extern void func_0FCF38(Pose *pose, char *ring);
extern void func_0E8948(float *basis, float *rotation);
extern void func_0EC3A0(Pose *out, Pose *a, Pose *b);
extern void func_0ECD00(Pose *out, void *unused, Pose *in, float x, float y, float z);
extern void func_13EB00(char *effect, char *definition, float *pose, float *offset, Vec3 *direction);
extern void func_12A020(char *trail, char *definition, void *pose);
extern void func_11DDA0(char *light, char *definition);
extern void func_12B488(void **voice, int index);
extern void *func_12B2C0(int index, SoundGroup *group, Vec3 *position, void **voice, float inner, float outer, float volume, float pitch);

static __inline__ float RandRange(float low, float high)
{
    float span = high - low;

    return low + span * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void MakeBasis(Basis *out, Vec3 *forward)
{
    func_0EBEC0(&out->right, &out->up, forward);
    Copy(&out->forward, forward);
}

static __inline__ void MultiplyPose(Pose *out, Pose *parent, Pose *child)
{
    func_0EC3A0(out, parent, child);
}

static __inline__ void ScalePose(Pose *out, Pose *in, float scale)
{
    func_0ECD00(out, 0, in, scale, scale, scale);
}

static __inline__ float DistanceSq(const Vec3 *a, const Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ void ClearCounters(Counters *counters)
{
    counters->third = 0;
    counters->first = 0;
    counters->second = 0;
}

static __inline__ void PlayNear(int index, Vec3 *position, void **voice)
{
    Listener *listener;
    SoundGroup *group;
    SoundInfo *info;

    if (voice != 0 && *voice != 0) {
        func_12B488(voice, index);
    }
    listener = &D_00177D78;
    group = &D_002F2FE0[index];
    if (DistanceSq(&listener->position, position) > group->range) {
        return;
    }
    info = &D_0015D5C8[index];
    func_12B2C0(index, group, position, voice, info->inner, info->outer, info->volume, info->pitch);
}

void func_10ADB8(Request *request)
{
    Vec3 position;
    Vec3 direction;
    Basis basis;
    Pose world;
    Pose local;
    int granted;
    Shot *shot;
    Config *config;
    Range *range;
    int *mode;
    Hook *hook;
    Hook *end;
    Hook *current;
    Basis *view = &D_002F3D68;
    float scale = request->scale;

    shot = (Shot *)func_080558(&granted, &D_002EF910, 1);
    if (granted == 0) {
        return;
    }
    config = request->config;
    mode = &D_0016FF58[config->id];
    range = request->range;
    func_0FFB58(&position, &direction, range->emitter, (float)request->step / (float)request->steps);
    shot->size_218 = RandRange(range->low, range->high);
    shot->scale_21C = scale;
    Copy(&shot->position_C4, &position);
    MakeBasis(&basis, &direction);
    func_0E8A98(&shot->rotation_B4, &basis);
    func_0EA938(&shot->offset_44, view, &config->offset);
    AddScaled(&shot->origin_1FC, &request->origin, &shot->offset_44, -0.5f);
    shot->start_1E4 = position;
    shot->table_234 = D_0016FF60;
    shot->config_230 = config;
    shot->value_220 = config->value_04;
    shot->value_224 = config->value_08;
    shot->value_228 = 1.0f;
    func_0E98E8(&shot->pose_54);
    shot->w_22C = 0;
    shot->b_D0 = 0;
    shot->b_D1 = 0;
    shot->kind_D2 = request->kind;
    shot->w_22C = 0;
    if (request->flags & 1) {
        shot->b_D0 = 2;
    }
    hook = D_0016FF50.begin;
    end = hook + D_0016FF50.count;
    while (hook != end) {
        if (hook->init != 0) {
            hook->init(shot);
        }
        hook++;
    }
    func_0FCF28(shot->ring_D4);
    func_0FCF38(&shot->pose_54, shot->ring_D4);
    func_0E8948((float *)&local.basis, (float *)&shot->rotation_B4);
    local.position = shot->position_C4;
    MultiplyPose(&world, &shot->pose_54, &local);
    ScalePose(&shot->pose_84, &world, shot->size_218);
    ClearCounters(&shot->counters_2A0);
    func_13EB00(shot->effect_238, D_0015C808, (float *)&shot->pose_84, (float *)&D_0016FF10, &world.basis.forward);
    func_12A020(shot->trail_2AC, D_002EFA00, &shot->pose_84);
    func_11DDA0(shot->light_338, D_002EFA20);
    shot->voice_3E4 = 0;
    PlayNear(0x15, &shot->pose_84.position, &shot->voice_3E4);
    shot->mode = *mode;
    current = &D_0016FF50.begin[shot->mode];
    if (current->enter != 0) {
        current->enter(shot);
    }
}

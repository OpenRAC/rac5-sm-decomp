/* The pinned build first differs at the frame allocation in all 15
   placements. Recover the shared vector and particle argument layouts,
   including the endpoint copies and the named sqrtf call sites. */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float vectors[12];
    Vec4 position;
} Matrix;

typedef struct {
    char pad00[0x24];
    unsigned int key;
} ObjectType;

typedef struct {
    char pad00[0x1D];
    unsigned char use_horizontal_motion;
} TargetFlags;

typedef struct Player Player;
typedef struct EffectObject EffectObject;
typedef struct EffectParticle EffectParticle;

typedef struct {
    char pad00[0xDC];
    void (*update)(void *);
    char padE0[4];
    Player *player;
} ObjectCallbacks;

struct EffectObject {
    Matrix transform;
    ObjectType *type;
    char pad44[4];
    ObjectCallbacks *callbacks;
    char pad4C[8];
    TargetFlags *flags;
};

typedef struct {
    char pad00[0x14];
    unsigned short flags;
    char pad16[0x2A];
} PlayerInput;

struct Player {
    Matrix transform;
    char pad40[0x80];
    PlayerInput input;
    short animation;
    char pad102[6];
    unsigned short motion_state;
    unsigned short pending_motion_state;
    char pad10C[0x498];
    EffectObject *effect_object;
    char pad5A8[0x3B8];
    unsigned long long flags;
    char pad968[0x38];
    int input_id;
    char pad9A4[0x29];
    unsigned char input_active;
    char pad9CE[0x1AA];
    unsigned int next_motion_state;
    int motion_counter;
    float motion_speed;
    float travel_distance;
    int motion_timer;
    EffectObject *target;
    float entry_phase;
    float segment_phase;
    Vec4 initial_position;
    Vec3 travel_step;
    char padBB4[0x15];
    unsigned char transition_flag;
    char padBCA[1];
    unsigned char particles_started;
};

typedef struct {
    char pad00[0x24];
    int mode;
} GameState;

extern GameState *D_001F3FAC;
typedef union {
    Vec3 position;
    Vec4 vector;
} ParticleOffset;

extern ParticleOffset D_001F4A20;
extern int D_001F4A30;
extern int D_001F4A34;
extern Vec4 D_00217E78;

extern int func_03C360(char *object);
extern int func_04DA70(Player *player, unsigned int index, float blend, int first, int second, float rate);
extern void func_135F18(EffectObject *target);
extern int func_023B38(char *record);
extern void func_0DD328(int type, int color, int parent, Vec3 *offset,
                        float scale, float pitch, int mode, float speed, float a, float b);
extern void func_126100(Vec4 *out, Matrix *matrix, Vec4 *point);
extern EffectParticle *func_0E3400(unsigned char kind, const Vec4 *from, const Vec3 *to,
                                   const Vec4 *axis, unsigned int color, unsigned int alternate_color,
                                   unsigned char a, unsigned char b, int mode, int resource,
                                   unsigned char active, unsigned char alternate,
                                   float width, float lifetime);
extern unsigned int func_0011C8(void);
extern void func_0DB228(int kind, const Vec3 *position, const Vec4 *axis,
                        unsigned int color, unsigned int alternate_color, void *matrix,
                        int mode, int tag, float a, float b, float c, float d, float e);
extern float sqrtf(float value);

static __inline__ Vec3 difference(const Vec4 *to, const Vec4 *from)
{
    Vec3 delta;

    delta.x = to->x - from->x;
    delta.y = to->y - from->y;
    delta.z = to->z - from->z;
    return delta;
}

static __inline__ float squared_length(const Vec3 *vector)
{
    return vector->x * vector->x + vector->y * vector->y + vector->z * vector->z;
}

static __inline__ void scale_to_length(Vec3 *vector, float length)
{
    float squared = squared_length(vector);

    if (!(squared < 2.384185791015625e-7f)) {
        float scale = length / sqrtf(squared);

        vector->x *= scale;
        vector->y *= scale;
        vector->z *= scale;
    }
}

static __inline__ float interpolate(float from, float to, float phase)
{
    float phase_squared;
    float weight;

    if (phase <= 0.0001f)
        return from;
    if (0.999f <= phase)
        return to;
    phase_squared = phase * phase;
    weight = (-2.0f * phase_squared) * phase + phase_squared * 3.0f;
    return (to - from) * weight + from;
}

static __inline__ void enter_motion(Player *player)
{
    Vec3 delta;

    player->animation = 0x25;
    player->transition_flag = 0;
    func_04DA70(player, 0x3B, 0.1f, 0, 1, 0.0f);
    func_135F18(player->target);
    delta = difference(&player->target->transform.position, &player->transform.position);
    player->travel_distance = sqrtf(squared_length(&delta));

    if (player->target->flags->use_horizontal_motion) {
        player->next_motion_state = 4;
        player->travel_step = difference(&player->target->transform.position, &player->transform.position);
        player->travel_step.y = 0.0f;
        scale_to_length(&player->travel_step, 0.10000000894069672f);
    } else {
        player->next_motion_state = 3;
        player->travel_distance -= 1.0f;
        player->initial_position = player->transform.position;
        player->motion_timer = 0;
        player->motion_counter = 0;
        if (3.0f < player->travel_distance)
            player->motion_speed = 0.40000003576278687f / (player->travel_distance - 3.0f);
        else
            player->motion_speed = 1.0f;
    }
}

void func_066E70(void *context)
{
    EffectObject *object = context;
    Player *player = object->callbacks->player;
    Vec4 origin;
    Vec3 current, end, next, delta, step;
    const Vec4 *target_position;
    const Vec4 *camera_position;
    float phase, distance, scale;
    unsigned int segments, index;

    if (player->target == 0 || object->type->key != 0x4B6F098C || func_03C360((char *)player))
        return;

    phase = player->entry_phase + 0.20000001788139343f;
    player->entry_phase = phase < 1.0f ? phase : 1.0f;
    if (player->animation != 0x25 && player->motion_state == 999) {
        if (1.0f <= player->entry_phase) {
            enter_motion(player);
        } else {
            int input = func_023B38((char *)player);
            int keep = 0;

            if (player->effect_object != 0 && (player->flags & (1ULL << 37)) != 0
                && player->input_active && player->input_id != 1 && input == 7) {
                unsigned int mask = D_001F3FAC->mode == 2 ? 0x2200 : 0x2000;

                keep = (player->input.flags & mask) != 0;
            }
            if (!keep) {
                player->effect_object->callbacks->update = 0;
                player->effect_object->callbacks->player = player;
                player->pending_motion_state = 0;
                player->motion_state = 0;
                return;
            }
        }
    }

    if (player->particles_started)
        return;
    player->particles_started = 1;
    func_0DD328(D_001F4A34, 0xFF30FFFF, (int)object, &D_001F4A20.position,
                0.25f, 0.005f, 0, 2.00003981590271f, 0.0f, 0.0f);
    func_0DD328(D_001F4A30, 0xFF00FF00, (int)object, &D_001F4A20.position,
                0.5f, 0.005f, 0, 2.00003981590271f, 0.0f, 0.0f);

    func_126100(&origin, &object->transform, &D_001F4A20.vector);
    current.x = origin.x;
    current.y = origin.y;
    current.z = origin.z;
    target_position = &player->target->transform.position;
    phase = player->entry_phase;
    end.x = interpolate(current.x, target_position->x, phase);
    end.y = interpolate(current.y, target_position->y, phase);
    end.z = interpolate(current.z, target_position->z, phase);
    delta.x = end.x - current.x;
    delta.y = end.y - current.y;
    delta.z = end.z - current.z;
    distance = sqrtf(squared_length(&delta));
    segments = (int)(distance / 0.4f);
    if (__builtin_fabsf(distance) < 0.0001f)
        return;

    scale = 0.4f / distance;
    step.x = delta.x * scale;
    step.y = delta.y * scale;
    step.z = delta.z * scale;
    current.x += player->segment_phase * step.x;
    current.y += player->segment_phase * step.y;
    current.z += player->segment_phase * step.z;
    next.x = current.x + step.x;
    next.y = current.y + step.y;
    next.z = current.z + step.z;
    for (index = 0; index < segments; index++) {
        unsigned int color = index == 0 ? 0x0000FF00 : 0x4000FF00;

        if (index == segments - 1)
            next = end;

        func_0E3400(1, &origin, &next, &D_00217E78,
                    color, 0x4000FF00, 0, 0, 3, 13, 1, 0, 0.4f, 1.0f);
        func_0E3400(0, &origin, &next, &D_00217E78,
                    0xFF40FFFF, 0xFF40FFFF, 0, 0, 1, 12, 1, 0, 0.05f, 1.0f);
        current = next;
        origin.x = current.x;
        origin.y = current.y;
        origin.z = current.z;
        next.x += step.x;
        next.y += step.y;
        next.z += step.z;
    }

    camera_position = &((const Matrix *)func_0011C8())->position;
    delta = difference(camera_position, &origin);
    scale_to_length(&delta, 0.3f);
    current.x = origin.x + delta.x;
    current.y = origin.y + delta.y;
    current.z = origin.z + delta.z;
    func_0DB228(1, &current, &D_00217E78, 0xFF30FFFF, 0xFF30FFFF, 0, 1, 10,
                0.0f, 1.0f, 0.07f, 0.0f, 0.005f);
    func_0DB228(0, &current, &D_00217E78, 0xFF00FF00, 0xFF00FF00, 0, 1, 10,
                0.0f, 0.5f, 0.07f, 0.0f, 0.005f);

    player->segment_phase += 0.15f;
    if (1.0f < player->segment_phase)
        player->segment_phase -= 1.0f;
}

/* RAC5 role
 * Symbol: func_14B190
 * Name: UpdateBolts
 * Kind: inferred
 * Subsystem: Pickups / Bolts
 * Confidence: high
 * Behavior: Updates all pick-up pieces of a list for one frame. A piece that
 *   follows a support is moved with it, or thrown into the air when the
 *   support is gone. Falling pieces take a movement step with collision,
 *   bouncing pieces turn into their resting direction, resting pieces near the
 *   camera rotate slowly and now and then show a flash, and pieces near the
 *   player fly to him on a smoothed path. A piece that arrives adds its value
 *   to the counter, plays a sound for at most one piece per frame and is
 *   replaced by the last piece of its group. One piece per frame also gets its
 *   rotation made orthonormal again.
 * Evidence: func_14AC00, func_14AC50, func_14AD20 and func_14AEA8 set the
 *   states 0 to 3 of the same record. func_049AF0 adds the value from the type
 *   table D_00206F30 to the global counter clamped at 99999999, and the target
 *   of state 3 is the position in D_0021C8C0. That the pieces are bolts is
 *   inferred from the counter and from the actor class of the neighbouring
 *   grid functions.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x14C4B8
 */

/* LEVEL_09.REL:0x14C4B8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} Rotation;

typedef struct {
    Vec3 axis;
    float sine;
    float cosine;
} Spin;

typedef struct {
    u8 flags;
    u8 hits;
    Vec3 velocity;
    Spin spin;
    float elapsed;
    Vec3 normal;
    float remaining;
} FallMotion;

typedef struct {
    float speed;
    Spin spin;
    float time;
    float forward_x;
    float forward_z;
    float blend;
} BounceMotion;

typedef struct {
    float side;
    int timer;
} RestMotion;

typedef struct {
    Vec3 direction;
    float speed;
    float time;
    int trail;
} HomingMotion;

typedef struct {
    char pad00[0x64];
    u32 flags;
} Support;

typedef struct {
    u16 state;
    u16 type;
    Rotation rotation;
    Vec3 position;
    float distance;
    Support *support;
    Vec3 local;
    union {
        FallMotion fall;
        BounceMotion bounce;
        RestMotion rest;
        HomingMotion homing;
    };
    float time_left;
} Bolt;

typedef struct BoltGroup {
    struct BoltGroup *next;
    char pad04[8];
    Bolt *items;
    int count;
} BoltGroup;

typedef struct {
    char pad00[8];
    BoltGroup *groups;
    char pad0c[0xC];
    int count;
} BoltList;

typedef struct {
    int kind;
    int value;
    float radius;
    char pad0c[0x20];
} BoltType;

typedef struct {
    float gravity;
    float spin_drag;
    float reserved08[0x13];
} MotionParameters;

typedef struct {
    Vec3 normal;
    u16 flags;
    Support *support;
    int kind;
} Contact;

typedef struct {
    int sounds[0x91];
    char queue[0x22C];
    int flash;
    int trail;
    char pad478[0x10];
    float touch_range;
    float collect_range;
    float target_height;
    u8 dirty;
} Grid;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Actor;

typedef struct {
    int next;
} Cursor;

extern "C" {
extern Cursor D_001F0EFC;
extern BoltType D_00206F30[];
extern char D_00206F10[];
extern char D_001F0EB8[];
extern char D_001F0EC8[];
extern char D_00201A78[];
extern void *D_001DDDB8;
extern MotionParameters D_003792B8;
extern Grid D_00379318;
extern float D_003792A8;
extern float D_003792AC;
extern float D_003792B0;
extern float D_003792B4;
extern float D_0037930C;
extern float D_00379310;
extern Actor D_0021C8C0;

extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);
extern float fabsf(float value);
extern float floorf(float value);
extern void func_02D3A0(void *queue);
extern void func_02D3C8(void *queue);
extern void func_02DF68(FallMotion *motion, void *queue, Vec3 *position, Contact *contact, MotionParameters *parameters, float radius, float left);
extern int func_02E1F8(BounceMotion *motion, Vec3 *position, MotionParameters *parameters);
extern void func_1220C8(Rotation *out, const Rotation *in, int unused, float x, float y, float z, float sine, float cosine);
extern void func_11FDD0(Vec3 *out, Support *support, Vec3 *in, int unused);
extern void func_11EF40(Vec3 *out, Support *support, Vec3 *in);
extern void func_11AD88(Vec3 *out, float first, float second);
extern void func_1200A8(Vec3 *right, Vec3 *up, const Vec3 *forward, const Vec3 *up_hint, const Vec3 *other);
extern void func_122278(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *in_right, Vec3 *in_up, Vec3 *in_forward, float sine, float cosine);
extern void func_14A450(void);
extern int func_14AB50(const Vec3 *point);
extern void func_14AC00(Bolt *bolt, void *range, Vec3 *direction, float sine, float cosine);
extern void func_14AC50(Bolt *bolt);
extern void func_14AD20(Bolt *bolt, Vec3 *up, Vec3 *right, float x, float z);
extern void func_14AEA8(Bolt *bolt);
extern Actor *func_0011D8(void);
extern int func_027298(void);
extern void func_049AF0(int amount);
extern void func_1CB0F8(int effect, void *name, Vec3 *position, int count, float a, float b);
extern void func_1CBAF0(int effect, void *name, Vec3 *position, void *direction, int count, float a, float b);
void func_14B190(BoltList *list);
}

extern void PlaySoundAt(int sound, Vec3 *position, void *result, void *bank, float volume) __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float NextSeed(float seed)
{
    float k = (float)(int)(seed * 7.826379e-06f);

    return fabsf((seed - k * 127773.0f) * 16807.0f - k * 2836.0f);
}

static inline float RandomAim(Vec3 *direction, float low, float high)
{
    float seed = (float)rand();
    float first = seed;
    float second;

    seed = NextSeed(seed);
    second = seed;
    seed = NextSeed(seed);
    func_11AD88(direction, first, second);
    return seed * 4.656613e-10f * (high - low) + low;
}

static inline float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static inline void StartFall(Bolt *bolt, void *range, Vec3 *direction, float sine, float cosine)
{
    func_14AC00(bolt, range, direction, sine, cosine);
}

static inline void Throw(Bolt *bolt)
{
    Vec3 direction;
    float angle = RandomAim(&direction, (0.02f * STEP), 0.072f);
    float cosine = cosf(angle);
    float sine = SineFromCosine(angle, cosine);

    StartFall(bolt, D_00206F10, &direction, sine, cosine);
}

static inline int IsHidden(u32 flags)
{
    return !(flags & 1);
}

static inline bool IsGone(const Support *support)
{
    return (support->flags & 0x2E) || IsHidden(support->flags);
}

static inline void ResetFall(FallMotion *motion)
{
    motion->elapsed = 0.0f;
    motion->flags = 0;
    motion->hits = 0;
}

static inline void LoseSupport(Bolt *bolt)
{
    bolt->support = 0;
    switch (bolt->state) {
    case 0:
        ResetFall(&bolt->fall);
        break;
    case 1:
    case 2:
        Throw(bolt);
        break;
    }
}

static inline void FollowSupport(Bolt *bolt)
{
    if (bolt->support) {
        if (IsGone(bolt->support)) {
            LoseSupport(bolt);
        } else {
            func_11EF40(&bolt->position, bolt->support, &bolt->local);
        }
    }
}

static inline void UpdateLocal(Bolt *bolt)
{
    if (bolt->support) {
        func_11FDD0(&bolt->local, bolt->support, &bolt->position, 0);
    }
}

static inline void SlowSpin(Bolt *bolt, float keep)
{
    float cosine = bolt->fall.spin.cosine * keep + (1.0f - keep);
    float sine = bolt->fall.spin.sine * keep;
    float inverse = 1.0f / Sqrt(cosine * cosine + sine * sine);

    bolt->fall.spin.cosine = cosine * inverse;
    bolt->fall.spin.sine = sine * inverse;
}

static inline void StepMotion(Bolt *bolt, FallMotion *motion, void *queue, Vec3 *position, Contact *contact,
                              MotionParameters *parameters, float radius, float left)
{
    if (bolt->fall.flags & 4) {
        SlowSpin(bolt, parameters->spin_drag);
    } else {
        func_02DF68(motion, queue, position, contact, parameters, radius, left);
    }
}

static inline void ApplySpin(Bolt *bolt, FallMotion *motion)
{
    func_1220C8(&bolt->rotation, &bolt->rotation, 0, bolt->fall.spin.axis.x, bolt->fall.spin.axis.y, bolt->fall.spin.axis.z,
                motion->spin.sine, motion->spin.cosine);
}

static inline void ApplyBounceSpin(Bolt *bolt, BounceMotion *motion)
{
    func_1220C8(&bolt->rotation, &bolt->rotation, 0, bolt->bounce.spin.axis.x, bolt->bounce.spin.axis.y, bolt->bounce.spin.axis.z,
                motion->spin.sine, motion->spin.cosine);
}

static inline bool IsHeld(const Contact *contact)
{
    if (contact->flags & 8) {
        return true;
    }
    return false;
}

static inline bool HasContact(const Contact *contact)
{
    return contact->kind != -1;
}

static inline bool Normalize(Vec3 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (length < 2.3841858e-07f) {
        return false;
    }
    inverse = 1.0f / Sqrt(length);
    v->x = inverse * v->x;
    v->y = inverse * v->y;
    v->z = inverse * v->z;
    return true;
}

static inline void NormalizeRaw(Vec3 *v)
{
    float inverse = 1.0f / Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x = inverse * v->x;
    v->y = inverse * v->y;
    v->z = inverse * v->z;
}

static inline void Copy3(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void LookAlong(Bolt *bolt, const Vec3 *forward, const Vec3 *up, const Vec3 *right)
{
    func_1200A8(&bolt->rotation.right, &bolt->rotation.up, forward, up, right);
    Copy3(&bolt->rotation.forward, forward);
}

static inline int GetValue(BoltType *type)
{
    if (func_027298()) {
        return type->value << 2;
    }
    return type->value;
}

static inline float Min(float a, float b)
{
    return (a + b - fabsf(a - b)) * 0.5f;
}

static inline float SmoothStep(float t)
{
    if (t < 0.5f) {
        return 2.0f * t * t;
    }
    t = 1.0f - t;
    return 1.0f - 2.0f * t * t;
}

static inline void TurnAroundY(Vec3 *v, float sine, float cosine)
{
    float x = v->x;
    float z = v->z;

    v->x = x * cosine + z * sine;
    v->z = z * cosine - x * sine;
}

static inline void Roll(Rotation *r, float sine, float cosine)
{
    float x = r->right.x;
    float y = r->right.y;
    float z = r->right.z;
    float ux = r->up.x;
    float uy = r->up.y;
    float uz = r->up.z;

    r->right.x = cosine * x + sine * ux;
    r->right.y = cosine * y + sine * uy;
    r->right.z = cosine * z + sine * uz;
    r->up.x = cosine * ux - sine * x;
    r->up.y = cosine * uy - sine * y;
    r->up.z = cosine * uz - sine * z;
}

static inline void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline int RandomInt(int low, u32 count)
{
    int value = (u32)rand() % count;

    value += low;
    return value;
}

static inline float RandomSign(void)
{
    return floorf((float)rand() * 4.656613e-10f + 0.5f) * 2.0f - 1.0f;
}

void func_14B190(BoltList *list)
{
    int play = 1;
    int index;
    BoltGroup *group;

    func_02D3A0(&D_00379318.queue);
    index = D_001F0EFC.next;
    D_001F0EFC.next = index + 1;
    if (D_001F0EFC.next >= list->count) {
        D_001F0EFC.next = 0;
    }
    for (group = list->groups; group != 0; group = group->next) {
        Bolt *bolt = group->items;
        Bolt *end = bolt + group->count;
        int count;

        do {
            BoltType *type = &D_00206F30[bolt->type];

            FollowSupport(bolt);
            switch (bolt->state) {
            case 0: {
                Contact contact;
                float time_left = bolt->time_left - 1.0f;
                u8 flags;

                contact.kind = -1;
                contact.flags = 0;
                StepMotion(bolt, &bolt->fall, &D_00379318.queue, &bolt->position, &contact, &D_003792B8, type->radius, time_left);
                ApplySpin(bolt, &bolt->fall);
                if (contact.kind == 2) {
                    bolt->support = contact.support;
                } else if (HasContact(&contact)) {
                    bolt->support = 0;
                }
                UpdateLocal(bolt);
                flags = bolt->fall.flags;
                if ((flags & 1) || time_left <= 1.0f || IsHeld(&contact)) {
                    func_14AEA8(bolt);
                    break;
                }
                if ((flags & 0x20) && func_14AB50(&bolt->position)) {
                    func_14AEA8(bolt);
                    break;
                }
                if (flags & 6) {
                    func_14AC50(bolt);
                } else if (flags & 0x10) {
                    bolt->time_left = 50.0f;
                } else {
                    bolt->time_left = time_left;
                }
                break;
            }
            case 1: {
                int moving = func_02E1F8(&bolt->bounce, &bolt->position, &D_003792B8);
                float blend;

                UpdateLocal(bolt);
                if (func_14AB50(&bolt->position)) {
                    func_14AEA8(bolt);
                    break;
                }
                blend = bolt->bounce.blend + (2.0f / 25.0f);
                if (blend < 1.0f) {
                    Vec3 forward;

                    ApplyBounceSpin(bolt, &bolt->bounce);
                    bolt->bounce.blend = blend;
                    forward.x = bolt->rotation.forward.x * (1.0f - blend) + bolt->bounce.forward_x * blend;
                    forward.y = bolt->rotation.forward.y * (1.0f - blend);
                    forward.z = bolt->rotation.forward.z * (1.0f - blend) + bolt->bounce.forward_z * blend;
                    if (Normalize(&forward)) {
                        LookAlong(bolt, &forward, &bolt->rotation.up, &bolt->rotation.right);
                    }
                } else if (!moving) {
                    func_14AD20(bolt, &bolt->rotation.up, &bolt->rotation.right, bolt->bounce.forward_x, bolt->bounce.forward_z);
                }
                break;
            }
            case 2:
                FollowSupport(bolt);
                if (bolt->distance < 35.0f) {
                    float side = bolt->rest.side;
                    float sine = D_003792A8 * side;
                    float roll = D_003792B0 * side;
                    float cosine = D_003792AC;
                    float x = bolt->rotation.forward.x;
                    float z = bolt->rotation.forward.z;
                    int timer;

                    Roll(&bolt->rotation, roll, D_003792B4);
                    TurnAroundY(&bolt->rotation.right, sine, cosine);
                    TurnAroundY(&bolt->rotation.up, sine, cosine);
                    TurnAroundY(&bolt->rotation.forward, sine, cosine);
                    bolt->position.x += (bolt->rotation.forward.x - x) * -0.3f;
                    bolt->position.z += (bolt->rotation.forward.z - z) * -0.3f;
                    timer = bolt->rest.timer - 1;
                    if (timer != 0) {
                        bolt->rest.timer = timer;
                    } else {
                        Actor *actor;

                        bolt->rest.timer = RandomInt(224, 128);
                        actor = func_0011D8();
                        if (actor) {
                            float place_x = bolt->position.x;
                            float place_z = bolt->position.z;

                            if (bolt->rotation.forward.x * (actor->position.x - place_x)
                                    + bolt->rotation.forward.z * (actor->position.z - place_z) < 0.0f) {
                                Vec3 point;
                                float px = bolt->position.x + bolt->rotation.forward.x * -0.1f;
                                float pz = bolt->position.z + bolt->rotation.forward.z * -0.1f;

                                point.x = px;
                                point.y = bolt->position.y;
                                point.z = pz;
                                func_1CB0F8(D_00379318.flash, D_001F0EB8, &point, 1, 0.0f, 0.0f);
                            }
                        }
                    }
                    if (func_14AB50(&bolt->position)) {
                        func_14AEA8(bolt);
                    }
                }
                break;
            case 3: {
                Actor *hero = &D_0021C8C0;
                const Vec3 *goal = &hero->position;
                float speed = Min(0.408f, bolt->homing.speed + (0.060000006f * (STEP * STEP)));
                float time = bolt->homing.time + (1.0f / 50.0f);
                float dx = bolt->homing.direction.x;
                float dy = bolt->homing.direction.y;
                float dz = bolt->homing.direction.z;
                float goal_x = goal->x;
                float goal_y = goal->y + D_00379318.target_height;
                float goal_z = goal->z;
                float step_x = bolt->position.x + dx * speed;
                float step_y = bolt->position.y + dy * speed;
                float step_z = bolt->position.z + dz * speed;
                float blend = SmoothStep(time);
                float rest = 1.0f - blend;
                float x;
                float y;
                float z;
                float ox;
                float oy;
                float oz;
                float distance;
                float inverse;
                int trail;

                x = step_x * rest + goal_x * blend;
                y = step_y * rest + goal_y * blend;
                z = step_z * rest + goal_z * blend;
                ox = goal_x - x;
                oy = goal_y - y;
                oz = goal_z - z;
                distance = ox * ox + oy * oy + oz * oz;
                if (distance < D_00379318.collect_range) {
                    func_049AF0(GetValue(type));
                    if (play && rand() < 0x3FFFFFFF) {
                        PlaySoundAt(D_00379318.sounds[bolt->type], &bolt->position, 0, D_001DDDB8, 0.0f);
                        play = 0;
                    }
                    goto remove;
                }
                if (distance > 1024.0f) {
                    func_049AF0(GetValue(type));
                    goto remove;
                }
                bolt->homing.time = time;
                bolt->homing.speed = speed;
                inverse = 1.0f / Sqrt(distance);
                Set(&bolt->homing.direction, dx * 0.88f + ox * inverse * 0.12f, dy * 0.88f + oy * inverse * 0.12f,
                    dz * 0.88f + oz * inverse * 0.12f);
                func_122278(&bolt->rotation.right, &bolt->rotation.up, &bolt->rotation.forward, &bolt->rotation.right,
                            &bolt->rotation.up, &bolt->rotation.forward, D_0037930C, D_00379310);
                Set(&bolt->position, x, y, z);
                trail = bolt->homing.trail - 1;
                if (trail != 0) {
                    bolt->homing.trail = trail;
                } else {
                    Vec3 point;

                    bolt->homing.trail = RandomInt(2, 1);
                    point = bolt->position;
                    point.y += RandomSign() * 0.18f;
                    func_1CBAF0(D_00379318.trail, D_001F0EC8, &point, D_00201A78, 1, 0.0f, 0.0f);
                }
                break;
            }
            }
            bolt++;
            continue;

        remove:
            end--;
            *bolt = *end;
        } while (bolt != end);
        count = end - group->items;
        group->count = count;
        if (index < count) {
            Bolt *current = &group->items[index];

            if (current->state == 2) {
                current->rotation.forward.y = 0.0f;
            }
            NormalizeRaw(&current->rotation.forward);
            LookAlong(current, &current->rotation.forward, &current->rotation.up, &current->rotation.right);
            index += 0xFFFF;
        }
        index -= count;
    }
    func_02D3C8(&D_00379318.queue);
    if (D_00379318.dirty) {
        func_14A450();
    }
}

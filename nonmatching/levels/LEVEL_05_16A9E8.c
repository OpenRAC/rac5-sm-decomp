/* USA REL, pinned compiler and linker.
 * 1208/1208 text bytes, first difference 0x4.
 * Packed table first difference 0x14.
 * Revisit the entry live ranges and the case blocks around the four random draws.
 */
/* Medical Outpost actor state transition. The state comparison uses the
 * full request and the final store uses its low byte.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;
typedef struct {
    unsigned char pad00[4];
    Vec4 *positions;
} PositionSource;
typedef struct {
    unsigned char pad00[0x18], flags, pad19[3];
} Entry;
typedef struct {
    unsigned char pad00[0x58];
    Entry *entries;
} Owner;
typedef struct {
    unsigned char pad00[0x14];
    PositionSource *source;
    unsigned char pad18[0x14];
    Owner *owner;
} ActorData;
typedef struct Link Link;
struct Link {
    Link *next;
    unsigned char pad04[0x10];
    Link *previous;
};
typedef struct {
    Link *next;
    unsigned char pad04[8];
    unsigned short flags;
    unsigned char pad0e[6];
    Link *previous;
    float started;
    unsigned char pad1c[0x64];
    float timer, f84, angle;
    unsigned char ready, pad8d[3], slot, pad91, position_index, moving;
} ActorState;
typedef struct {
    unsigned char pad00[8];
    float speed;
} Anim;
typedef struct {
    unsigned char pad00[0x45], state, counter, pad47;
    Anim *anim;
    unsigned char pad4c[8];
    ActorData *data;
    ActorState *transition;
    unsigned char pad5c[8];
    unsigned int flags, color;
    unsigned char pad6c[4];
    float timer;
    unsigned char pad74[4];
    unsigned int control;
} Actor;
typedef struct {
    unsigned char pad00[0x14];
    float f14, f18, f1c, f20;
} Sound;
typedef struct {
    unsigned char pad00[4];
    float time;
} TimeState;
typedef struct {
    unsigned char pad00[0x2c];
    float maximum, minimum;
    unsigned char pad34[4];
    Sound *sound;
} MotionConfig;
typedef struct Voice Voice;

extern MotionConfig D_001F6A70;
extern int rand(void);
extern float func_07A098(Actor *, unsigned int);
extern void func_07A398(Actor *, unsigned int, float, int, int, float);
extern void func_16BCB8(Actor *, Vec3 *);
extern void func_15FC28(Owner *, int);
extern TimeState *func_0198F0(void);
extern void func_16BC90(Actor *, Vec3 *);
extern void func_16B728(Actor *, Vec3 *);
extern void func_15FDA0(Owner *, int);
extern void func_07A1C8(Actor *, float, unsigned int);
extern void func_07E070(Actor *, int, Voice **, int, int, int, unsigned char, int,
                        float, float, float, float);
extern float func_07A298(Actor *, unsigned int);

void func_16A9E8(Actor *actor, int state)
{
    ActorData *data = actor->data;
    ActorState *transition = actor->transition;
    Vec3 position;
    float low, span;
    Sound *sound;

    if (actor->state == state)
        return;

    switch (state) {
    case 7:
        low = 0.0f;
        span = func_07A098(actor, 0) - low;
        func_07A398(actor, 0, 0.125f, 0, 1,
                    span * ((float)rand() * (1.0f / 2147483648.0f)) + low);
        break;
    case 8: {
        const Vec4 *target;

        transition->moving = 1;
        func_07A398(actor, 3, 0.125f, 0, 1, 0.0f);
        target = &data->source->positions[transition->position_index];
        position.x = target->x;
        position.y = target->y;
        position.z = target->z;
        func_16BCB8(actor, &position);
        break;
    }
    case 9:
        func_15FC28(data->owner, transition->slot);
        transition->started = func_0198F0()->time + 0.75f;
        func_16BC90(actor, &position);
        func_16B728(actor, &position);
        func_07A398(actor, 3, 0.125f, 0, 1, 0.0f);
        actor->counter = 0;
        break;
    case 10:
        if (data->owner->entries[transition->slot].flags & 1)
            func_15FDA0(data->owner, transition->slot);
        actor->counter = 0;
        func_07A398(actor, 1, (float)rand() * (1.0f / 2147483648.0f) * 0.375f + 0.125f,
                    0, 1, 0.0f);
        break;
    case 11:
        func_07A1C8(actor, 0.0f, 0);
        actor->flags &= ~0x20u;
        transition->f84 = 0.0f;
        transition->ready = 0;
        low = D_001F6A70.minimum;
        span = D_001F6A70.maximum - low;
        transition->timer = low + span * ((float)rand() * (1.0f / 2147483648.0f));
        transition->angle = 3.14159274f;
        sound = D_001F6A70.sound;
        if (sound)
            func_07E070(actor, (int)sound, 0, 0, 0, 0, 0, 1,
                        sound->f14, sound->f18, sound->f1c, sound->f20);
        break;
    case 12:
        if (transition->previous) {
            transition->previous->next = transition->next;
            if (transition->next)
                transition->next->previous = transition->previous;
            transition->previous = 0;
        }
        transition->f84 = 0.0f;
        transition->ready = 0;
        low = D_001F6A70.minimum;
        span = D_001F6A70.maximum - low;
        transition->timer = low + span * ((float)rand() * (1.0f / 2147483648.0f));
        transition->angle = 3.14159274f;
        break;
    case 13:
        actor->color = 0xFFFFFF;
        actor->flags |= 0xC00;
        if (transition->previous) {
            transition->previous->next = transition->next;
            if (transition->next)
                transition->next->previous = transition->previous;
            transition->previous = 0;
        }
        func_07A1C8(actor, 0.0f, 0);
        actor->control &= 0xFFF0FFFF;
        transition->flags |= 8;
        break;
    case 14:
        actor->timer = 0.0f;
        actor->counter = 0;
        actor->color = ~0u;
        actor->flags &= ~0x800u;
        actor->flags |= 0x408;
        func_07A398(actor, 4, 0.125f, 0, 1, actor->timer);
        break;
    case 15:
        func_07A298(actor, 2);
        actor->counter = 0;
        /* fall through */
    case 16:
        actor->timer = 0.0f;
        break;
    case 17:
        func_07A1C8(actor, 0.0f, 7);
        actor->anim->speed = 1.0f;
        break;
    case 18:
        actor->flags &= ~0x800u;
        func_07A398(actor, 8, 0.125f, 0, 1, 0.0f);
        break;
    }

    actor->state = state;
}

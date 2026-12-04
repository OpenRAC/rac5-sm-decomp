/* USA LEVEL_09.REL at 0x17E7A0. pinned linked 892/888 bytes.
 * 91 differing words. First difference at +0x08.
 * Recover whether the fan update shared an inline effect-release helper with its initializer.
 */

typedef struct Object Object;
typedef struct Voice Voice;
typedef struct {
    char pad00[0x14];
    float mix[4];
} Sound;
typedef struct {
    Object *objects[8];
    char pad20;
    unsigned char count;
} EffectGroup;
typedef struct {
    Object *panels[8];
    Object *effects;
    Object *cover;
    Object *trigger;
    Object *activator;
} FanLinks;
typedef struct {
    float angle;
    Voice *voice;
} FanState;
struct Object {
    char pad00[0x34];
    float y;
    char pad38[0xD];
    unsigned char mode;
    unsigned char latched;
    char pad47[0xD];
    union {
        FanLinks *fan;
        EffectGroup *effects;
    } links;
    FanState *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};
typedef struct {
    char pad00[0x100];
    short mode;
    short requested_mode;
} Player;

extern Sound *D_001F2484;
extern Sound *D_001F2488;
extern Player D_0021C8C0;
extern int rand(void);
extern void func_07D450(Object *object, int sound, Voice **voice, int loop,
                       int c4, int b1, unsigned char priority, int b0,
                       float f0, float f1, float f2, float f3);
extern void func_081010(Object *object);
extern void func_079108(Object *object, int notify);
extern void func_17EB18(Object *object);
extern char *func_019740(void);
extern int func_0810E8(Object *object, char *point);

static __inline__ void StartSound(Object *object, Sound *sound, Voice **voice)
{
    if (sound != 0)
        func_07D450(object, (int)sound, voice, 0, 0, 0, 0, 1,
                    sound->mix[0], sound->mix[1], sound->mix[2], sound->mix[3]);
}

static __inline__ void Accelerate(FanState *state)
{
    if (state->angle < 0.10471976548433304f)
        state->angle += 0.0011111112544313073f;
}

void func_17E7A0(Object *object)
{
    FanLinks *links = object->links.fan;
    FanState *state = object->state;
    unsigned int i;
    unsigned int count;

    if (object->mode == 0) {
        if (links->activator->mode != 1)
            return;
        StartSound(object, D_001F2488, 0);
        object->mode = 1;
        state->angle = -0.03333333507180214f;
        object->timer = 0.0f;
        i = 0;
        do {
            func_081010(links->panels[i]);
            ++i;
        } while (i < 8);
        links->cover->flags |= 0x10;
        for (i = 0; i < links->effects->links.effects->count; ++i) {
            Object *effect = links->effects->links.effects->objects[(unsigned char)i];
            effect->timer = ((float)rand() * 4.656612873077393e-10f) * (1.0f / 30.0f) + 0.0f;
        }
    } else if (object->mode == 1) {
        Accelerate(state);
        object->timer += 1.0f / 30.0f;
        if (object->timer >= 4.0f) {
            StartSound(object, D_001F2484, &state->voice);
            object->latched = 0;
            object->mode = 2;
        } else {
            func_17EB18(object);
            count = links->effects->links.effects->count;
            for (i = 0; i < count; ++i) {
                Object *effect = links->effects->links.effects->objects[(unsigned char)i];
                effect->timer += 1.0f / 30.0f;
                effect->y -= effect->timer;
                if (object->y <= -23.0f)
                    func_079108(object, 1);
            }
        }
    } else if (object->mode == 2) {
        char *point = func_019740();
        if (func_0810E8(links->trigger, point)) {
            if (D_0021C8C0.mode != 0x3B)
                D_0021C8C0.requested_mode = 0x3B;
            object->latched = 0;
        } else if (object->latched == 0) {
            D_0021C8C0.requested_mode = 0x3C;
            object->latched = 1;
        }
        Accelerate(state);
        func_17EB18(object);
    }
}

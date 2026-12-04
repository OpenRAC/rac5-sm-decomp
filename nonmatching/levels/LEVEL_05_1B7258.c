/* USA hit callback for the registered actor class. */
typedef struct Obj Obj;
typedef struct Actor Actor;
typedef struct Item Item;
typedef struct Voice Voice;

typedef int (*ApplyHit)(Actor *target, int element, int hit_class,
                        float *position, float *direction, Actor *source, float damage);

typedef struct {
    unsigned char unknown[0x20];
    ApplyHit apply_hit;
} ActorClass;

struct Actor {
    unsigned char unknown00[0x30];
    float position[4];
    ActorClass *actor_class;
    unsigned char unknown44[2];
    unsigned char variant;
    unsigned char unknown47[0x11];
    unsigned char *state;
};

typedef struct {
    int kind;
    float damage;
    int element;
    int hit_class;
} DamageInfo;

typedef struct {
    unsigned char unknown[0x14];
    float parameters[4];
} SoundInfo;

extern float D_00215FC0[][11];
extern DamageInfo D_00207C58[];
extern float sqrtf(float value);
extern int func_026460(void);
extern int func_027118(void);
extern unsigned int func_1C3208(void);
extern void func_07DE20(void *actor, float *position, int heading, int elevated);
extern unsigned int func_12CED8(float *position, int index, Item *skip,
                                  int context, int flags, int group, int filter, int radius);
extern long long func_073160(char *actor);
extern void func_073378(int actor, int index, int element, int flags, float strength);
extern void func_1C3218(void);
extern void func_0EBA70(unsigned int index, float *position);
extern unsigned int func_0231D0(unsigned int index);
extern void func_07E070(Obj *actor, int sound, Voice **handle, int loop, int state, int bank,
                            unsigned char priority, int local, float volume, float pan,
                            float pitch, float range);
extern void func_073F40(int owner, struct Obj *actor, int tag, int flags, float duration);
extern Obj *func_18E9E8(float scale, int kind, Obj *owner, int flag);

int func_1B7258(Actor *source, Actor *target, const float *point)
{
    unsigned char *state = source->state;
    Actor *owner = *(Actor **)state;
    int rank = func_026460() - 1;
    int difficulty = func_027118();
    float damage = D_00215FC0[difficulty][rank];
    float direction[4];
    float position[4];
    float special_position[4];
    float length_squared;
    int result;

    if (*(int *)((unsigned char *)owner + 0x5D0) == 13) {
        damage = 0.0f;
    } else if (source->variant == 0 && *(short *)((unsigned char *)owner + 0x100) == 18) {
        damage *= 1.6f;
    }

    direction[0] = target->position[0] - owner->position[0];
    direction[2] = target->position[2] - owner->position[2];
    direction[1] = 0.0f;
    direction[3] = 0.0f;
    length_squared = direction[0] * direction[0] + direction[2] * direction[2];
    if (!(length_squared < 0x1p-22f)) {
        float inverse = 1.0f / sqrtf(length_squared);
        direction[0] = inverse * direction[0];
        direction[2] = inverse * direction[2];
    }
    position[0] = point[0];
    position[1] = point[1];
    position[2] = point[2];
    position[3] = 1.0f;
    result = target->actor_class->apply_hit(target, 2, 1, position, direction, source, damage);
    ((Actor **)(state + 4))[state[0xCA]] = target;

    switch (*(int *)((unsigned char *)owner + 0x5D0)) {
    case 5:
        if (func_1C3208()) {
            const SoundInfo *sound;
            ApplyHit apply_hit;
            func_07DE20(target, special_position, 0, 0);
            apply_hit = target->actor_class->apply_hit;
            if (apply_hit) {
                DamageInfo *hit = &D_00207C58[246];
                float special_damage = hit->damage;
                if (hit->kind == 2)
                    special_damage *= 0.5f;
                apply_hit(target, hit->element, hit->hit_class,
                          special_position, direction, source, special_damage);
            }
            func_12CED8(position, 0xF7, (Item *)source, (int)owner, 0, 0x129, 0x101, 0x36);
            if (func_073160((char *)target) && result)
                func_073378((int)target, 0xF8, 0, 0, 0.0f);
            func_1C3218();
            func_0EBA70(13, special_position);
            sound = (const SoundInfo *)func_0231D0(4);
            if (sound)
                func_07E070((Obj *)source, (int)sound, 0, 0, 0, 0, 0, 1,
                             sound->parameters[0], sound->parameters[1],
                             sound->parameters[2], sound->parameters[3]);
        }
        break;
    case 1:
        if (func_073160((char *)target) && result)
            func_073378((int)target, 0xF0, 0, 0, 0.0f);
        break;
    case 13:
        if (func_073160((char *)target) && result)
            func_073378((int)target, 0x101, 0, 0, 0.0f);
        func_073F40((int)owner, (Obj *)target, 0x102, 0, 180.0035858154297f);
        break;
    case 6:
        func_18E9E8(45.0f, (int)owner, (Obj *)target, 1);
        break;
    }
    ++state[0xCA];
    return result;
}

/* The divpad profile links 1004 of 1044 bytes and first differs at +0xFC.
 * Retry after checking the four-argument position helper and the direction length calculation.
 */

/* RAC5 role
 * Symbol: func_1C7AF8
 * Name: OnGadgetHit
 * Kind: descriptive
 * Subsystem: Weapons / Hit response
 * Confidence: high
 * Behavior: Hit callback of a projectile or gadget. It damages the target
 *   with a value from a table by difficulty and gadget level, which becomes 0
 *   in owner mode 13 and 1.6 times larger for owner type 18, with the
 *   horizontal direction from the owner to the target. It then adds the target
 *   to the hit list and applies the extra effect of the owner's mode: an area
 *   hit with a sound, a damage-over-time entry, a timed effect or a spawned
 *   attachment. It returns the result of the damage callback.
 * Evidence: The class callback at 0x20 receives the damage and direction,
 *   D_00218D58 supplies the second hit, func_131560 damages the objects around
 *   the point and func_0809D0 starts the sound. func_074340 and func_074F08
 *   register effects on the target. The names of the owner modes are unknown.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x1C8FC0
 */

/* LEVEL_01.REL:0x1C8FC0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Item Item;

typedef int (*Handler)(float damage, Item *target, int element, int hit_class, float *position, float *direction, Item *source);

typedef struct Class {
    char pad_00[0x20];
    Handler handler_20;
} Class;

typedef struct HitList {
    Item *owner_00;
    Item *targets_04[49];
    char pad_C8[2];
    unsigned char next_CA;
} HitList;

struct Item {
    char pad_00[0x30];
    float position_30[4];
    Class *class_40;
    char pad_44[2];
    unsigned char modifier_46;
    char pad_47[0x58 - 0x47];
    HitList *hits_58;
    char pad_5C[0x100 - 0x5C];
    short type_100;
    char pad_102[0x5D0 - 0x102];
    int mode_5D0;
};

typedef struct DamageInfo {
    int kind;
    float damage;
    int element;
    int hit_class;
} DamageInfo;

typedef struct SoundInfo {
    char pad_00[0x14];
    float volume_14;
    float pitch_18;
    float attenuation_1C;
    float range_20;
} SoundInfo;

extern float D_0022A170[][11];
extern DamageInfo D_00218D58[];

extern float sqrtf(float x);
extern int func_027720(void);
extern int func_028300(void);
extern unsigned int func_1D3E10(void);
extern void func_1D3E20(void);
extern void func_080780(Item *target, float *position, int follow, int drift);
extern unsigned int func_131560(float *position, int index, Item *skip, Item *owner, int record, int p6, int p7, int p8, float range);
extern long func_074128(Item *target);
extern void func_074340(Item *target, int index, int a2, int a3, float extra);
extern void func_0EF930(unsigned int index, float *position);
extern SoundInfo *func_024238(unsigned int index);
extern void func_0809D0(Item *item, SoundInfo *sound, void *handle, int loop, int a4, int a5, int priority, int a7, float volume, float pitch, float attenuation, float range);
extern void func_074F08(Item *owner, Item *target, int code, int extra, float duration);
extern void *func_191CF8(float scale, Item *owner, Item *target, int enabled);

static inline float GetDamage(const DamageInfo *info)
{
    switch (info->kind) {
    case 0:
    case 1:
        return info->damage;
    case 2:
        return info->damage * 0.5f;
    default:
        return info->damage;
    }
}

static inline void Damage(Item *target, int index, float *position, float *direction, Item *source)
{
    if (target->class_40->handler_20 != 0) {
        const DamageInfo *info = &D_00218D58[index];

        target->class_40->handler_20(GetDamage(info), target, info->element, info->hit_class, position, direction, source);
    }
}

static inline void AddCombo(Item *target, int index, int result)
{
    if (func_074128(target) != 0 && result != 0)
        func_074340(target, index, 0, 0, 0.0f);
}

static inline void SetLength(float *v, float length)
{
    float square = v[0] * v[0] + v[2] * v[2];

    if (square < 2.3841858e-07f)
        return;
    square = length / sqrtf(square);
    v[0] = square * v[0];
    v[2] = square * v[2];
}

int func_1C7AF8(Item *source, Item *target, float *point)
{
    HitList *hits = source->hits_58;
    Item *owner = hits->owner_00;
    int level = func_027720() - 1;
    int upgrade = func_028300();
    float damage = D_0022A170[upgrade][level];
    float direction[4];
    float at[4];
    float center[4];
    int result;
    SoundInfo *sound;

    if (owner->mode_5D0 == 13)
        damage = 0.0f;
    else if (source->modifier_46 == 0 && owner->type_100 == 18)
        damage *= 1.6f;

    direction[0] = target->position_30[0] - owner->position_30[0];
    direction[2] = target->position_30[2] - owner->position_30[2];
    direction[1] = 0.0f;
    direction[3] = 0.0f;
    SetLength(direction, 1.0f);

    at[0] = point[0];
    at[1] = point[1];
    at[2] = point[2];
    at[3] = 1.0f;
    result = target->class_40->handler_20(damage, target, 2, 1, at, direction, source);
    hits->targets_04[hits->next_CA] = target;

    switch (owner->mode_5D0) {
    case 5:
        if (func_1D3E10() != 0) {
            func_080780(target, center, 0, 0);
            Damage(target, 246, center, direction, source);
            func_131560(at, 0xF7, source, owner, 0, 0x129, 0x101, 0x36, 2.0f);
            AddCombo(target, 0xF8, result);
            func_1D3E20();
            func_0EF930(13, center);
            sound = func_024238(4);
            if (sound != 0)
                func_0809D0(source, sound, 0, 0, 0, 0, 0, 1, sound->volume_14, sound->pitch_18, sound->attenuation_1C, sound->range_20);
        }
        break;
    case 1:
        AddCombo(target, 0xF0, result);
        break;
    case 13:
        AddCombo(target, 0x101, result);
        func_074F08(owner, target, 0x102, 0, (180.0035858f / STEP));
        break;
    case 6:
        func_191CF8(37.0f, owner, target, 1);
        break;
    }
    hits->next_CA++;
    return result;
}

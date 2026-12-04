/* Dispatches the actor's hit and plays its sound and visual effect.
 * USA LEVEL_01:0x1641D8, 792/792 bytes with gnu-ee-trial-divpad -O2 -G0.
 * First linked difference +0x24 is the first target guard. Revisit the
 * history-scan exit and the position components live on the fallback path.
 */
typedef struct Actor Actor;
typedef struct SoundVoice SoundVoice;

typedef struct {
    unsigned char pad_00[0x20];
    int (*receive_hit)(Actor *target, int element, int hit_class, float *position,
                       float damage, float *direction, Actor *source);
} ActorClass;

typedef struct {
    unsigned char pad_00[8];
    float damage_scale;
    unsigned int effect_index;
} AttackConfig;

typedef struct {
    char *owner_record;
    Actor *target;
    int attack_index;
    AttackConfig *config;
    unsigned char pad_10[0x218 - 0x10];
    Actor *hit_targets[4];
    unsigned char pad_228[0x25C - 0x228];
    unsigned char scaled_attack;
    unsigned char pad_25D[0x267 - 0x25D];
    unsigned char hit_count;
} AttackState;

struct Actor {
    unsigned char pad_00[0x30];
    float position[3];
    unsigned char pad_3C[4];
    ActorClass *class_info;
    unsigned char pad_44[4];
    void (*update)(Actor *actor);
    unsigned char pad_4C[0x58 - 0x4C];
    AttackState *attack;
};

typedef struct {
    int kind;
    float damage;
    int element;
    int hit_class;
} DamageInfo;

typedef struct {
    unsigned char pad_00[0x14];
    float ratios[4];
} SoundResource;

extern DamageInfo D_00218D58[];
extern float sqrtf(float value);
extern void func_0807B0(Actor *actor, float *position, int a2, int a3);
extern int func_015D88(char *record, int event, char *object, int mode);
extern void func_1644F0(Actor *actor, float *position);
extern unsigned int func_024238(unsigned int index);
extern void func_0809D0(Actor *actor, int sound, SoundVoice **handle, int loop,
                        int c4, int b1, unsigned char priority, int b0,
                        float f0, float f1, float f2, float f3);
extern void func_0EF930(unsigned int index, float *position);

void func_1641D8(Actor *actor)
{
    AttackState *attack = actor->attack;
    float position[3];
    SoundResource *sound;
    Actor **entry;
    Actor **end;
    int already_hit = 0;

    if (!attack->target || !attack->target->update || !attack->target->class_info ||
        !attack->target->class_info->receive_hit)
        goto nearby;

    entry = attack->hit_targets;
    end = entry + attack->hit_count;
    for (; entry != end; ++entry) {
        if (*entry == attack->target) {
            already_hit = 1;
            break;
        }
    }
    if (!already_hit) {
    float direction[3];
    float *origin = actor->position;
    float *target = attack->target->position;
    float length_squared;
    float damage;
    DamageInfo *info;
    int index;
    int result;

    direction[0] = target[0] - origin[0];
    direction[1] = target[1] - origin[1];
    direction[2] = target[2] - origin[2];
    length_squared = direction[0] * direction[0] +
                     direction[1] * direction[1] +
                     direction[2] * direction[2];
    if (!(length_squared < 0x1p-22f)) {
        float scale = 1.0f / sqrtf(length_squared);

        direction[0] *= scale;
        direction[1] *= scale;
        direction[2] *= scale;
    }

    func_0807B0(actor, position, 0, 0);
    index = attack->scaled_attack ? 0x9E : 0xA6;
    info = &D_00218D58[index + attack->attack_index];
    if (attack->scaled_attack) {
        switch (info->kind) {
        case 0:
        case 1:
            damage = info->damage;
            break;
        case 2:
            damage = info->damage * 0.5f;
            break;
        default:
            damage = info->damage;
            break;
        }
        damage *= attack->config->damage_scale;
    } else {
        switch (info->kind) {
        case 0:
        case 1:
            damage = info->damage;
            break;
        case 2:
            damage = info->damage * 0.5f;
            break;
        default:
            damage = info->damage;
            break;
        }
    }

    result = attack->target->class_info->receive_hit(
        attack->target, info->element, info->hit_class, origin, damage, direction, actor);
    if (attack->hit_count < 4) {
        attack->hit_targets[attack->hit_count] = attack->target;
        ++attack->hit_count;
    }
    func_015D88(attack->owner_record, 9, (char *)attack->target, result);
        goto play_effects;
    }

nearby:
    position[0] = actor->position[0];
    position[1] = actor->position[1];
    position[2] = actor->position[2];
    func_1644F0(actor, position);

play_effects:
    sound = (SoundResource *)func_024238(2);
    if (sound != 0) {
        func_0809D0(actor, (int)sound, 0, 0, 0, 0, 0, 1,
                    sound->ratios[0], sound->ratios[1], sound->ratios[2], sound->ratios[3]);
    }
    func_0EF930(attack->config->effect_index, position);
}

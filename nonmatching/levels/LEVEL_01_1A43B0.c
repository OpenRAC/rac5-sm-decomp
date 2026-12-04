/* USA LEVEL_01.REL, pinned / gnu-ee-trial, -O2 -G0.
 * 660/688 linked bytes, 134 differing words, first difference +0x4.
 * Reopening condition: Confirm the damage wrapper contract and revisit the lifetime split and its live float constant.
 */

/* RynoRocket update. Keep timeout, impact and continued-flight paths
 * distinct, including the damage-reaction result delivered to the owner. */
typedef struct RynoRocket RynoRocket;
typedef struct RynoImpactObject RynoImpactObject;
typedef struct RynoRocketOwner RynoRocketOwner;
typedef struct RynoRocketVoice RynoRocketVoice;

typedef struct RynoRocketPoint {
    float x, y, z;
} RynoRocketPoint;

typedef struct RynoRocketVector {
    float x, y, z, w;
} RynoRocketVector;

typedef int (*RynoReaction)(RynoImpactObject *target, int element, int hit_class,
                            RynoRocketVector *position, RynoRocketVector *direction,
                            RynoRocket *projectile, float damage);

typedef struct RynoImpactClass {
    char pad_00[0x20];
    RynoReaction react;
} RynoImpactClass;

struct RynoImpactObject {
    char pad_00[0x40];
    RynoImpactClass *cls;
};

struct RynoRocketOwner {
    char pad_00[0x59C];
    RynoImpactObject *object;
};

typedef struct RynoRocketState {
    RynoRocketOwner *owner;
    char pad_04[4];
    unsigned int upgrade;
    RynoRocketPoint direction;
    float speed;
    RynoRocketVoice *voice;
    char pad_20[0xC];
    float lifetime;
} RynoRocketState;

struct RynoRocket {
    char pad_00[0x30];
    RynoRocketPoint position;
    char pad_3C[9];
    unsigned char phase;
    char pad_46[0x12];
    RynoRocketState *state;
    char pad_5C[0x14];
    float age;
};

typedef struct RynoRocketHit {
    char contact_data[0x10];
    RynoImpactObject *target;
    int kind;
    RynoRocketPoint position;
    float distance;
} RynoRocketHit;

typedef struct RynoRocketSound {
    char pad_00[0x14];
    float level, range, ratio, fade;
} RynoRocketSound;

typedef struct RynoRocketDamage {
    int kind;
    float amount;
    int element, hit_class;
} RynoRocketDamage;

extern const RynoRocketDamage D_00218D58[];
extern RynoRocketSound *D_00208C00;
extern void func_080B38(RynoRocketVoice *voice);
extern void func_0809D0(RynoRocket *rocket, int sound, RynoRocketVoice **voice,
                        int loop, int source, int fallback, unsigned char priority,
                        int play, float level, float range, float ratio, float fade);
extern void func_0EF930(int id, RynoRocketPoint *position);
extern void func_1A4660(RynoRocket *rocket);
extern int func_1A4C08(RynoRocket *rocket, RynoRocketHit *hit,
                       RynoRocketPoint *direction, RynoImpactObject *owner, float speed);
extern int func_015D88(RynoRocketOwner *owner, int event, RynoImpactObject *target,
                       int result);
extern unsigned int func_131560(RynoRocketPoint *position, unsigned int attack,
                                 RynoRocket *skip, RynoRocketOwner *owner, int event,
                                 int mode, int category, int mask, float radius);
extern void func_07C670(RynoRocket *rocket, int mode);
extern void func_1A51B8(RynoRocket *rocket);
extern void func_1A4D48(RynoRocket *rocket);

void func_1A43B0(RynoRocket *rocket)
{
    RynoRocketState *state = rocket->state;
    RynoRocketHit hit;
    RynoRocketSound *sound;
    RynoRocketPoint *direction;

    rocket->age += 1.0f;
    if (state->lifetime < rocket->age) {
        if (state->voice) {
            func_080B38(state->voice);
            state->voice = 0;
        }
        sound = D_00208C00;
        if (sound)
            func_0809D0(rocket, (int)sound, 0, 0, 0, 0, 0, 1,
                         sound->level, sound->range, sound->ratio, sound->fade);
        if (rocket->phase == 0)
            func_0EF930(state->upgrade < 3 ? 0x21 : 0x22, &rocket->position);
        func_07C670(rocket, 1);
        return;
    }

    if (rocket->phase == 0) {
        direction = &state->direction;
        func_1A4660(rocket);
        if (func_1A4C08(rocket, &hit, direction, state->owner->object, state->speed)) {
            if (hit.kind == 2) {
                RynoRocketVector contact, travel;
                RynoImpactObject *target = hit.target;

                contact.x = hit.position.x;
                contact.y = hit.position.y;
                contact.z = hit.position.z;
                contact.w = 1.0f;
                travel.x = direction->x;
                travel.y = direction->y;
                travel.z = direction->z;
                travel.w = 0.0f;
                if (target->cls->react) {
                    const RynoRocketDamage *damage = &D_00218D58[state->upgrade + 0xE7];
                    float amount = damage->amount;
                    int result;

                    if (damage->kind == 2)
                        amount *= 0.5f;
                    result = target->cls->react(target, damage->element, damage->hit_class,
                                                &contact, &travel, rocket, amount);
                    func_015D88(state->owner, 15, target, result);
                }
            }
            if (state->voice) {
                func_080B38(state->voice);
                state->voice = 0;
            }
            sound = D_00208C00;
            if (sound)
                func_0809D0(rocket, (int)sound, 0, 0, 0, 0, 0, 1,
                             sound->level, sound->range, sound->ratio, sound->fade);
            func_0EF930(0x21, &rocket->position);
            func_131560(&rocket->position, state->upgrade + 0xEB, rocket, state->owner,
                         15, 0x129, 0x101, 0x36, 1.0f);
            func_07C670(rocket, 1);
            return;
        }
    }
    func_1A51B8(rocket);
    func_1A4D48(rocket);
}

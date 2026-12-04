/* USA LEVEL_01.REL, pinned / gnu-ee-trial, -O2 -G0.
 * 1004/1084 linked bytes, 251 differing words, first difference +0x0.
 * Reopening condition: Compare the two collector loop shapes and qualify the differing ShockRocketShot placements before proposing shared bindings.
 */

/* ShockRocketShot update. The impact and proximity collectors use
 * separate radii and filters, and both can run on the impact frame. */
typedef struct ShockShot ShockShot;
typedef struct ShockShotTarget ShockShotTarget;
typedef struct ShockShotVoice ShockShotVoice;

typedef struct ShockShotPoint {
    float x, y, z;
} ShockShotPoint;

typedef struct ShockShotVector {
    float x, y, z, w;
} ShockShotVector;

typedef int (*ShockShotReaction)(ShockShotTarget *target, int element, int hit_class,
                                 ShockShotVector *position, ShockShotVector *direction,
                                 ShockShot *shot, float amount);

typedef struct ShockShotClass {
    char pad_00[0x20];
    ShockShotReaction react;
} ShockShotClass;

struct ShockShotTarget {
    char pad_00[0x40];
    ShockShotClass *cls;
    char pad_44[0x20];
    unsigned int flags;
};

typedef struct ShockShotOwner {
    char pad_00[0x59C];
    ShockShotTarget *object;
} ShockShotOwner;

typedef struct ShockShotState {
    ShockShotOwner *owner;
    ShockShotTarget *tracked;
    int effects[3];
    char pad_14[4];
    ShockShotPoint direction;
    float speed;
    char pad_28[8];
    unsigned short upgrade;
} ShockShotState;

struct ShockShot {
    char pad_00[0x30];
    ShockShotPoint position;
    char pad_3C[9];
    unsigned char phase;
    char pad_46[0x12];
    ShockShotState *state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
};

typedef struct ShockShotHit {
    char contact_data[0x10];
    ShockShotTarget *target;
    int kind;
    ShockShotPoint position;
    float distance;
} ShockShotHit;

typedef struct ShockShotSound {
    char pad_00[0x14];
    float level, range, ratio, fade;
} ShockShotSound;

typedef struct ShockShotDamage {
    int kind;
    float amount;
    int element, hit_class;
} ShockShotDamage;

extern const ShockShotDamage D_00218D58[];
extern const float D_00226DF0[];
extern ShockShotSound *D_00208CFC;
extern void func_0809D0(ShockShot *shot, int sound, ShockShotVoice **voice,
                        int loop, int source, int fallback, unsigned char priority,
                        int play, float level, float range, float ratio, float fade);
extern void func_168B50(ShockShot *shot, ShockShotPoint *position, int mode);
extern void func_07C670(ShockShot *shot, int mode);
extern void func_1AC288(ShockShot *shot);
extern int func_1ACA68(ShockShot *shot, ShockShotHit *hit, ShockShotPoint *direction,
                       ShockShotTarget *owner, float speed);
extern int func_1AC770(ShockShot *shot, ShockShotTarget *target, signed char mode);
extern int func_015D88(ShockShotOwner *owner, int event, ShockShotTarget *target,
                       int result);
extern unsigned int func_01C3E8(ShockShotTarget **items, int capacity,
                                 ShockShotPoint *position, int mode, int category,
                                 int filter, int enabled, float radius);
extern void func_1ACBA8(ShockShot *shot);
extern void func_16B070(int effect, ShockShotPoint *position);
extern void func_08CD10(ShockShotPoint *position, unsigned int color, float scale);

static __inline__ void play_impact(ShockShot *shot)
{
    ShockShotSound *sound = D_00208CFC;

    if (sound)
        func_0809D0(shot, (int)sound, 0, 0, 0, 0, 0, 1,
                     sound->level, sound->range, sound->ratio, sound->fade);
    func_168B50(shot, &shot->position, 0);
}

void func_1ABE48(ShockShot *shot)
{
    ShockShotState *state = shot->state;
    ShockShotHit hit;
    ShockShotTarget *nearby[3];
    unsigned int count, i;
    float radius;

    shot->timer -= 1.0f;
    if (shot->timer <= 0.0f) {
        if (shot->phase == 0)
            play_impact(shot);
        func_07C670(shot, 1);
        return;
    }

    if (shot->phase == 0) {
        func_1AC288(shot);
        if (func_1ACA68(shot, &hit, &state->direction, state->owner->object, state->speed)) {
            if (hit.kind == 2) {
                ShockShotVector position, direction;
                ShockShotTarget *target = hit.target;

                position.x = hit.position.x;
                position.y = hit.position.y;
                position.z = hit.position.z;
                position.w = 1.0f;
                direction.x = state->direction.x;
                direction.y = state->direction.y;
                direction.z = state->direction.z;
                direction.w = 0.0f;
                if (target->cls->react && !func_1AC770(shot, target, -1)) {
                    int result = -1;

                    if (target->cls->react) {
                        const ShockShotDamage *damage = &D_00218D58[state->upgrade + 0x5D];
                        float amount = damage->amount;

                        if (damage->kind == 2)
                            amount *= 0.5f;
                        result = target->cls->react(target, damage->element, damage->hit_class,
                                                    &position, &direction, shot, amount);
                    }
                    func_015D88(shot->state->owner, 8, target, result);
                }
            }
            play_impact(shot);
            count = func_01C3E8(nearby, 3, &shot->position, 0x169, 0x101, 0xAE3E, 1, 3.0f);
            for (i = 0; i < count; ++i)
                if (nearby[i]->cls->react)
                    func_1AC770(shot, nearby[i], -1);
            shot->phase = 1;
            shot->timer = 15.0f;
            shot->flags |= 0x20;
        }

        radius = D_00226DF0[state->upgrade];
        if (radius != 0.0f) {
            count = func_01C3E8(nearby, 3, &shot->position, 0x169, 0x101, 2, 1, radius);
            for (i = 0; i < count; ++i)
                if (nearby[i]->cls->react)
                    func_1AC770(shot, nearby[i], -1);
        }
    }

    func_1ACBA8(shot);
    for (i = 0; i < 3; ++i)
        func_16B070(state->effects[i], &shot->position);
    if (state->tracked && (state->tracked->flags & 6))
        state->tracked = 0;
    func_08CD10(&shot->position, 0xFFFFC080u, 10.0f);
}

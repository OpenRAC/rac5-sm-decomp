/* USA LEVEL_03.REL:18DC70. Places a row of effects and toggles them by distance.
 * Measured with pinned and gnu-ee-trial.
 * LEVEL_03.REL:18DC70: 696/720 linked bytes,
 * 180 differing words, first difference +0x0.
 * LEVEL_07.REL:1A2B38: 696/720 linked bytes,
 * 180 differing words, first difference +0x0.
 * Reopen when the following can be tested. Confirm the effect configuration
 * data bindings independently and match the initialization loop's by-value
 * argument layout.
 */

struct Vector3 {
    float x, y, z;
};

struct EffectConfig;

struct Slot {
    char pad00[0x3c];
    unsigned char disabled;
    char pad3d[3];
};

struct Effects {
    struct Vector3 positions[4];
    struct Slot slots[4];
    unsigned char hidden;
};

struct RowConfig {
    float spacing;
    float halfLength;
    char pad08[4];
    unsigned char count;
    unsigned char variant;
};

struct Actor {
    struct Vector3 axis;
    char pad0c[4];
    struct Vector3 along;
    char pad1c[0x14];
    struct Vector3 position;
    char pad3c[0xa];
    unsigned char initialized;
    char pad47[0xd];
    struct RowConfig *config;
    struct Effects *effects;
    char pad5c[0x1b];
    unsigned char radius;
};

extern struct EffectConfig D_00221218;
extern struct EffectConfig D_00221270;
extern int D_00221268;
extern int D_002212C0;

extern int func_1F5660(float span, struct Slot *slot, struct EffectConfig *config,
                        int kind, int position, float *axis, int along);
extern void func_01A0B0(float *out);
extern unsigned int fptoui(float input) __asm__("func_203908");

void func_18DC70(struct Actor *actor)
{
    struct RowConfig *config = actor->config;
    struct Effects *effects = actor->effects;
    struct Vector3 pos;
    float reference[4];
    unsigned int i, radius;
    int inRange;

    if (actor->initialized == 0) {
        struct Vector3 start;
        struct Slot *slot = effects->slots;
        struct Vector3 *point = effects->positions;
        float offset = -config->halfLength;
        unsigned char count = config->count;

        start.x = actor->position.x + actor->axis.x * offset;
        start.y = actor->position.y + actor->axis.y * offset;
        start.z = actor->position.z + actor->axis.z * offset;
        for (i = 0; i < config->count; i++) {
            struct EffectConfig *effect;
            int kind;
            float along = 1.0f / (float)count * (float)i * config->spacing;

            point->x = start.x + actor->along.x * along;
            point->y = start.y + actor->along.y * along;
            point->z = start.z + actor->along.z * along;
            if (config->variant == 0) {
                effect = &D_00221218;
                kind = D_00221268;
            } else {
                effect = &D_00221270;
                kind = D_002212C0;
            }
            func_1F5660(config->halfLength + config->halfLength, slot, effect, kind, (int)(long)point,
                        &actor->axis.x, (int)(long)&actor->along);
            slot->disabled = 1;
            slot++;
            point++;
        }
        actor->initialized = 1;
    }
    func_01A0B0(reference);
    radius = actor->radius;
    pos.x = reference[0] - actor->position.x;
    pos.y = reference[1] - actor->position.y;
    pos.z = reference[2] - actor->position.z;
    inRange = fptoui(pos.x * pos.x + pos.y * pos.y + pos.z * pos.z) < radius * radius;
    if (effects->hidden == 0) {
        if (inRange) {
            for (i = 0; i < config->count; i++)
                effects->slots[i].disabled = 0;
            effects->hidden = 1;
        }
    } else if (!inRange) {
        for (i = 0; i < config->count; i++)
            effects->slots[i].disabled = 1;
        effects->hidden = 0;
    }
}

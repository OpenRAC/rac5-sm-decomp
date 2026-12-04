/* USA LEVEL_10.REL [0x199130, 0x1993EC).
 * Isolated link with pinned (-quiet -O2 -G0), gnu-ee-trial and SN ld.
 * LEVEL_10: 668/700 linked bytes, 156 differing words,
 * first differing word +0x4.
 *
 * Retry: Recover the phase decision tree and the sound argument scheduling around 081000. Check
 * both shield spill paths.
 */

typedef struct Object Object;
typedef struct Voice Voice;

typedef struct {
    char pad00[0x1C];
    int phase;
    char pad20[4];
    float health;
    Object *panel;
    char pad2C[4];
    float shield;
    char pad34[0x11C];
    Voice *voice;
    float cooldown;
} State;

struct Object {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x12];
    State *state;
};

typedef struct {
    char pad00[0x14];
    float parameters[4];
} Sound;

extern Sound *D_003A02F0;
extern float D_0022DD30[];
extern int func_1B2328(Object *object, int element, int hitClass, float *point,
                       void *hitContext, Object *attacker);
extern void func_081000(Object *object, int sound, Voice **voice, int loop, int c4,
                        int b1, unsigned char priority, int b0,
                        float f0, float f1, float f2, float f3);
extern void func_199540(Object *obj, unsigned char mode);
extern int func_027B98(void);

int func_199130(Object *obj, int element, int hitClass, float *point,
                void *hitContext, Object *attacker, float damage)
{
    State *state = obj->state;

    if (state->panel != 0) {
        func_1B2328(state->panel, element, hitClass, point, hitContext, attacker);
        if (state->voice == 0) {
            Sound *sound = D_003A02F0;
            if (sound != 0)
                func_081000(obj, (int)sound, &state->voice, 0, 0, 0, 0, 1,
                            sound->parameters[0], sound->parameters[1],
                            sound->parameters[2], sound->parameters[3]);
        }
    }

    switch (obj->mode) {
    case 22:
    case 23:
        return 1;
    case 5:
    case 6:
    case 13:
    case 14:
    case 21:
        if (state->phase != 1 && state->phase != 5) {
            state->shield -= damage;
            if (state->shield < 0.0f) {
                damage = -state->shield;
                state->shield = 0.0f;
            }
        }
        state->health -= damage;
        if (state->health < 0.0f)
            state->health = 0.0f;
        return 2;
    }

    if (state->phase != 1 && state->phase != 5) {
        state->shield -= damage;
        if (state->shield < 0.0f)
            state->shield = 0.0f;
        if (state->phase == 3 && state->shield <= 0.0f)
            func_199540(obj, 5);
        return 1;
    }

    state->health -= damage;
    if (state->health < 0.0f)
        state->health = 0.0f;
    if (state->phase == 5) {
        if (state->health <= 0.0f) {
            func_199540(obj, 22);
            return 3;
        }
        if (obj->mode == 4 && hitClass != 0 && state->cooldown <= 0.0f)
            func_199540(obj, 21);
    } else if (state->health / D_0022DD30[func_027B98()] <= 0.66f) {
        func_199540(obj, 14);
    } else if (hitClass != 0 && state->cooldown <= 0.0f) {
        func_199540(obj, 13);
    }
    return 2;
}

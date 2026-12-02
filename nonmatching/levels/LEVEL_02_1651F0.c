/* Retained reconstruction for LEVEL_02.REL [0x1651F0, 0x16547C).
 *
 * The pinned SN link emitted 648 of 652 bytes. 151 words differ. First difference +0x20.
 *
 * Packed callback entries take an object. The effect assignment, alpha clamps and two state
 * transitions are represented.
 *
 * Cross-review the callback table and downstream local helper roles and recover the
 * definition-search pointer loop.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct Effect Effect;

typedef struct {
    unsigned char pad00[0x24];
    unsigned int type;
    unsigned char pad28[0x1c];
} EffectDef;

typedef struct {
    unsigned char pad00[0x34];
    EffectDef *definitions;
    unsigned int count;
} EffectTable;

typedef struct {
    Effect *anchor;
    unsigned char spawn;
    unsigned char compare_state;
    unsigned char ready;
} Setup;

typedef struct {
    unsigned char pad00[0x18];
    Vec3 offset;
    Effect *child;
    unsigned char expected_state;
} State;

struct Effect {
    unsigned char pad00[0x30];
    Vec3 position;
    unsigned char pad3c[9];
    unsigned char state;
    unsigned char pad46[0x0e];
    Setup *setup;
    State *work;
    unsigned char pad5c[0x14];
    float alpha;
};

extern EffectTable *D_0021BD50;
extern Effect *func_082E40(EffectDef *, unsigned int, Effect *, int);
extern void func_165480(Effect *, float);
extern void func_1656E8(Effect *);
extern int func_1654C0(Effect *);

void func_1651F0(Effect *self)
{
    Setup *setup = self->setup;
    State *state = self->work;

    if (setup->spawn && !state->child) {
        EffectDef *definition = 0;
        unsigned int i;
        for (i = 0; i < D_0021BD50->count; ++i) {
            if (D_0021BD50->definitions[i].type == 0x69657ff4) {
                definition = &D_0021BD50->definitions[i];
                break;
            }
        }
        state->child = definition ? func_082E40(definition, 0x31e27e77, self, 255) : 0;
        if (!state->child)
            setup->spawn = 0;
    }

    if (!setup->ready && setup->compare_state && state->expected_state != self->state)
        setup->ready = 1;
    func_165480(self, 1.0f);
    if (setup->anchor) {
        self->position.x = setup->anchor->position.x + state->offset.x;
        self->position.y = setup->anchor->position.y + state->offset.y;
        self->position.z = setup->anchor->position.z + state->offset.z;
        if (state->child) {
            state->child->position.x = self->position.x;
            state->child->position.y = self->position.y;
            state->child->position.z = self->position.z;
        }
        func_1656E8(self);
    }

    if (self->state == 1) {
        self->alpha += 0.13333334f;
        if (self->alpha > 1.0f)
            self->alpha = 1.0f;
        if (__builtin_fabsf(self->alpha - 1.0f) <= 0.00001f && func_1654C0(self))
            self->state = 0;
    } else if (self->state == 0) {
        self->alpha -= 0.13333334f;
        if (self->alpha < 0.0f)
            self->alpha = 0.0f;
        if (__builtin_fabsf(self->alpha - 0.0f) <= 0.00001f && func_1654C0(self))
            self->state = 1;
    }
}

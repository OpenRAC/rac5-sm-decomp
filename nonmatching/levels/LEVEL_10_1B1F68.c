/* USA LEVEL_10:1B1F68, 308-byte candidate; measured 11 December 2026.
 * Profile pinned, assembler gnu-ee-trial; options: default. Compiled 308
 * bytes, 77 of 77 words with the aggregate declaration below; 66 of 77 when
 * D_00211A74 is a plain pointer object. No matching credit.
 * Remaining issue: declaration evidence. The pool handle is read as the first
 * field of an aggregate so that GCC keeps its load after the stores of the
 * offset copy; read as a scalar, the load is scheduled above them and the
 * argument registers differ. Accepted LEVEL_10_1B3650.c declares D_00211A74 as
 * a scalar int, and no code or symbol shows an enclosing object.
 * Reopen with evidence for an aggregate at D_00211A74 (shared by both sources),
 * or a scalar form that keeps the load after the copy.
 */
typedef struct {
    int kind;
    float position[3];
    float offset[3];
    unsigned int color;
} Effect;

typedef struct {
    char pad00[0x64];
    unsigned int flags;
} Link;

typedef struct {
    char pad00[0x7C4];
    Effect effect;
    int count;
    float timer;
    Link *link;
    char pad7F0[0xC];
    float effectOffset[3];
} State;

typedef struct {
    char pad00[4];
    char *rows;
} Hdr;

typedef struct {
    char pad00[0x40];
    Hdr *hdr;
    unsigned char slot;
    char pad45[0x58 - 0x45];
    State *state;
} Obj;

static __inline__ void vcopy(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

typedef struct { void *pool; } EffectPool;
extern EffectPool D_00211A74;
extern float D_00230918[];
extern void func_07CCA0(Obj *o, int mode);
extern int func_081278(void *argument, void (*callback)(void *), unsigned int key);
extern void func_1B3558(void *p);
extern void func_1B4400(void *pool, Effect *effect, float scale);
extern void func_1B2650(Obj *o, void *m);

void func_1B1F68(Obj *o)
{
    State *state = o->state;

    if (state->link != 0) {
        if (state->link->flags & 6) {
            state->link = 0;
        }
    }
    if (state->link == 0) {
        func_07CCA0(o, 1);
        return;
    }
    func_081278(o, func_1B3558, 3);
    if (state->count != 0) {
        state->timer = state->timer - 1.0f;
        if (state->timer <= 0.0f) {
            state->count = state->count - 1;
            if (state->effect.color != 0) {
                vcopy(state->effect.offset, state->effectOffset);
                func_1B4400(D_00211A74.pool, &state->effect, D_00230918[state->count]);
            }
            state->timer = 3.0f;
        }
    }
    func_1B2650(o, *(void **)(o->hdr->rows + o->slot * 0x34 + 4));
}

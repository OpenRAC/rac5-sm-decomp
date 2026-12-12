/* USA LEVEL_10:1B1F68, 308-byte candidate; no matching credit.
 * Keep the scalar declaration from LEVEL_10_1B3650. The previous scalar
 * experiment reproduced 66 of 77 words on pinned GCC with GNU EE as.
 * Reopen with a scalar form that keeps the handle load after the copy.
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

extern int D_00211A74;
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
                func_1B4400((void *)D_00211A74, &state->effect, D_00230918[state->count]);
            }
            state->timer = 3.0f;
        }
    }
    func_1B2650(o, *(void **)(o->hdr->rows + o->slot * 0x34 + 4));
}

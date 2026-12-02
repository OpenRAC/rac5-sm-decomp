/* USA LEVEL_08.REL 0x19AF80, 412-byte candidate.
 * pinned/gnu-ee-trial at -O2 -G0 linked 428 bytes with
 * 105 differing words, first at +0x0.
 * Recover the scope or inline call form that avoids keeping shared FP arguments live through the fallback calls.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Ref Ref;

typedef struct {
    void *query;
} Config;

typedef struct {
    float time;
    char pad04[0x5C];
    Ref *hit;
    char pad64[4];
    Ref *ignore;
    char pad6C[0x10];
    unsigned char duration;
} State;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0x18];
    Config *config;
    State *state;
} Entity;

extern int func_1FA3F0(void *, void *, void *, int, int, float, float, float, float);
extern int func_19AED8(char *self);

void func_19AF80(Entity *o)
{
    State *state = o->state;
    Config *config = o->config;
    int hit;

    if (state->ignore != 0 && --state->duration == 0)
        state->ignore = 0;

    if (0.1666666716337204f <= state->time) {
        hit = func_1FA3F0(config->query, o, &o->pos, 0, (int)state->ignore,
                          0.0f, 1.0e30f, 0.9238795f, 1.000100016593933f);
        state->hit = hit != 0 ? *(Ref **)hit : 0;
        if (state->hit == 0)
            func_19AED8((char *)o);
    } else {
        hit = func_1FA3F0(config->query, o, &o->pos, 0, (int)state->ignore,
                          100.0f, 1.0e30f, 0.9238795f, 1.000100016593933f);
        state->hit = hit != 0 ? *(Ref **)hit : 0;
        if (state->hit == 0) {
            hit = func_1FA3F0(config->query, o, &o->pos, 0, (int)state->ignore,
                              100.0f, 1.0e30f, -1.000100016593933f, 1.000100016593933f);
            state->hit = hit != 0 ? *(Ref **)hit : 0;
            if (state->hit == 0)
                func_19AED8((char *)o);
        }
    }
}

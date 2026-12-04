/* USA LEVEL_04 0x19BED0, pinned with gnu-ee-trial.
 * Linked body 1996/1936 bytes, 493 differing words.
 * First differing word at +0x0.
 * Recover aggregate-copy lowering and the one-view iteration form around six static draw sites. A direct C memset declaration folded away the named calls, and the symbol alias retains all three.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y;
} Vec2;

typedef struct {
    unsigned char unused[0x14];
    float parameter[4];
} Effect;

typedef struct {
    unsigned char unused[0x10];
    Vec2 phase;
    float thirdPhase;
    void *effect;
} State;

typedef struct {
    float values[16];
} Transform;

typedef struct {
    Transform transform;
    unsigned char unused[0x18];
    State *state;
} Object;

typedef struct {
    int mode;
    float *transform;
    Vec2 scroll;
    Vec2 scale;
    unsigned int color;
} Draw;

extern unsigned int func_003258(void);
extern void func_083E30(Object *, Effect *, void **, int, int, int, int, int,
                        float, float, float, float);
extern void func_19C988(float *, float *);
extern void func_09BA78(void *, int, unsigned int, int, int, Draw *, unsigned int);
extern void *clear_bytes(void *, int, unsigned int) __asm__("memset");
extern Effect *D_00221E44;
extern const Vec2 D_0023D7B8, D_0023D7C0, D_0023D7C8;
extern unsigned int D_0020F934;
extern unsigned int D_002B6E28[], D_002B6E30[], D_002B6E38[];
extern unsigned char D_003B1500[];
extern unsigned int D_003B1980, D_003B1984, D_003B1988, D_003B198C;

static __inline__ void DrawLayer(Draw *draw, float *transform, Vec2 scroll,
                                Vec2 scale, unsigned int color, unsigned int texture)
{
    unsigned int view;

    draw->mode = 15;
    draw->transform = transform;
    draw->scroll = scroll;
    draw->scale = scale;
    draw->color = color;
    for (view = 0; view < 1; ++view) {
        if ((D_0020F934 & (1U << view)) != 0) {
            D_002B6E28[view] = 0;
            D_002B6E30[view] = 0;
            D_002B6E38[view] = 0xffffffffU;
            func_09BA78(D_003B1500, 24, texture, 0, 0, draw, view);
        }
    }
}

void func_19BED0(Object *object)
{
    State *state = object->state;
    const Transform *camera = (const Transform *)func_003258();
    Vec3 delta;
    Vec2 first, second, third;
    float transform[12];
    Draw draw;

    delta.x = camera->values[12] - object->transform.values[12];
    delta.y = camera->values[13] - object->transform.values[13];
    delta.z = camera->values[14] - object->transform.values[14];
    if (0.0f <= delta.x * camera->values[8] + delta.y * camera->values[9] + delta.z * camera->values[10]) {
        return;
    }

    if (state->effect == 0 && D_00221E44 != 0) {
        Effect *effect = D_00221E44;

        func_083E30(object, effect, &state->effect, 0, 0, 0, 0, 1,
                    effect->parameter[0], effect->parameter[1],
                    effect->parameter[2], effect->parameter[3]);
    }

    state->phase.x += 0.050000004f;
    if (state->phase.x > 1.0f) {
        state->phase.x -= 1.0f;
    }
    state->phase.y += 0.033333335f;
    if (state->phase.y > 1.0f) {
        state->phase.y -= 1.0f;
    }
    state->thirdPhase -= 0.016666668f;
    if (state->phase.y < 0.0f) {
        state->phase.y += 1.0f;
    }

    clear_bytes(&first, 0, sizeof(first));
    first.x = state->phase.x;
    clear_bytes(&second, 0, sizeof(second));
    second.x = state->phase.y;
    clear_bytes(&third, 0, sizeof(third));
    third.x = state->thirdPhase;
    func_19C988(transform, object->transform.values);

    if (0.0f < delta.x * object->transform.values[8] + delta.y * object->transform.values[9] +
               delta.z * object->transform.values[10]) {
        DrawLayer(&draw, transform, first, D_0023D7B8, 0xa000ff00U, D_003B1988);
        DrawLayer(&draw, transform, second, D_0023D7C0, 0x70ffffffU, D_003B198C);
        DrawLayer(&draw, transform, third, D_0023D7C8, 0x70ffffffU, D_003B198C);
    } else {
        DrawLayer(&draw, transform, first, D_0023D7B8, 0xff0000ffU, D_003B1980);
        DrawLayer(&draw, transform, second, D_0023D7C0, 0x70ffffffU, D_003B1984);
        DrawLayer(&draw, transform, third, D_0023D7C8, 0x70ffffffU, D_003B1984);
    }
}

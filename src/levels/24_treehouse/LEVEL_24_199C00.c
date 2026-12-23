/* RAC5 role
 * Symbol: func_199C00
 * Name: TreehouseEliteCloneMuscle::update
 * Kind: descriptive
 * Subsystem: Treehouse / Elite clone muscle
 * Confidence: high
 * Behavior: Per-frame update of the muscle clone. While the player is inside
 *   its volume it shows prompt text 0x2D3. When the prompt reports answer 1 it
 *   steps the pose counter from 0 to 10, removes the collision box from its
 *   grid at pose 10 and adds it again at the other poses, and starts the
 *   animation of the pose. Otherwise it plays its own chain of poses 2, 3, 4,
 *   5 and 7, 8, waiting for the end of an animation or for 15 frames.
 * Evidence: The class name comes from the callback table. func_07E278 is the
 *   point-in-volume test, func_0AED38 shows a prompt text and func_0AE8C8
 *   returns its result. func_08E070 and func_08E658 add and remove a grid
 *   entry, with the wide grid chosen for boxes above 8 units as in the
 *   accepted activate function. That func_0771B0 reports the end of an
 *   animation is assumed from its use.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x199C00; one complete USA placement
 */

/* LEVEL_24.REL:0x199C00 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char bytes[0x68];
} Grid;

typedef struct {
    char pad_00[0xC];
    int solid;
    int word_10;
    int word_14;
    char pad_18[0x1C];
} Material;

typedef struct {
    char pad_00[4];
    Material *materials;
    char pad_08[0x37];
    unsigned char kind;
} Class;

typedef struct {
    unsigned short handle;
    char pad_02;
    unsigned char grid;
    void *bounds;
    char pad_08[4];
    unsigned int phase;
    unsigned char attached;
} State;

typedef struct {
    char *volume;
} Setup;

typedef struct {
    char pad_00[0x40];
    Class *type;
    unsigned char material;
    char pad_45[0xF];
    Setup *setup;
    State *state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
} Clone;

typedef struct {
    char pad_00[0x30];
    Vec4 position;
} Player;

extern Grid D_001FB5F8[];
extern Player D_00201040;

extern int func_0771B0(Clone *object, int flag);
extern void func_077238(Clone *object, float time, unsigned int animation);
extern void func_077408(Clone *object, unsigned int animation, float blend, int a, int b, float start);
extern int func_07C030(Vec4 *low, Vec4 *high, void *bounds);
extern int func_07E278(char *volume, const Vec4 *point);
extern void func_08E070(Grid *grid, unsigned short *handle, const Vec4 *low, const Vec4 *high, unsigned int kind);
extern void func_08E658(Grid *grid, unsigned int index);
extern int func_0AE8C8(void);
extern void func_0AED38(int a, char *text, int b, int c);
extern char *func_127FB0(int id);

static __inline__ Player *GetPlayer(void)
{
    return &D_00201040;
}

static __inline__ unsigned int GetKind(const Clone *owner)
{
    unsigned int kept = owner->flags & 0x1420;
    Material *material = &owner->type->materials[owner->material];
    unsigned int open = kept | 1;
    unsigned int kind = open | 0x80;

    if (material->solid == 0)
        kind = open;
    if (material->word_10 != 0)
        kind |= 0x100;
    if (material->word_14 != 0)
        kind |= 0x200;
    if (owner->type->kind == 1)
        kind |= 0x800;
    if (((owner->flags >> 3) & 1) != 0)
        kind |= 0x400;
    return kind;
}

static __inline__ void Remove(Grid *grid, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_08E658(grid, *handle);
        *handle = 0xFFFF;
    }
}

static __inline__ void Detach(State *state)
{
    Remove(&D_001FB5F8[state->grid], &state->handle);
    state->attached = 0;
}

static __inline__ int ChooseGrid(const Vec4 *low, const Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Attach(Clone *object, State *state)
{
    Vec4 low;
    Vec4 high;
    unsigned int kind = GetKind(object) | 0x4010;
    unsigned int grid;

    if (func_07C030(&low, &high, state->bounds)) {
        grid = ChooseGrid(&low, &high);
        state->grid = grid;
        func_08E070(&D_001FB5F8[grid], &state->handle, &low, &high, kind);
    }
    state->attached = 1;
}

void func_199C00(Clone *object)
{
    Setup *setup = object->setup;
    State *state = object->state;

    if (!func_07E278(setup->volume, &GetPlayer()->position))
        return;

    func_0AED38(1, func_127FB0(0x2D3), 0, 0);
    if (func_0AE8C8() == 1) {
        state->phase++;
        if (state->phase > 10)
            state->phase = 0;
        if (state->phase == 10) {
            if (state->attached)
                Detach(state);
        } else {
            if (!state->attached)
                Attach(object, state);
        }
        func_077238(object, 0.0f, state->phase);
        return;
    }

    switch (state->phase) {
    case 2:
        if (func_0771B0(object, 0)) {
            state->phase = 3;
            func_077408(object, 3, 0.1f, 0, 1, 0.0f);
            object->timer = 0.0f;
        }
        break;
    case 3:
        object->timer += 1.0f;
        if (object->timer > 15.0f) {
            state->phase = 4;
            func_077408(object, 4, 0.1f, 0, 1, 0.0f);
            object->timer = 0.0f;
        }
        break;
    case 4:
        if (func_0771B0(object, 0)) {
            state->phase = 5;
            func_077408(object, 5, 0.1f, 0, 1, 0.0f);
        }
        break;
    case 7:
        if (func_0771B0(object, 0)) {
            state->phase = 8;
            func_077408(object, 8, 0.1f, 0, 1, 0.0f);
        }
        break;
    default:
        object->timer = 0.0f;
        break;
    }
}

/* RAC5 role
 * Symbol: func_164290
 * Name: ChangeObjectState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Changes the state of a level object: finishes the old state,
 *   then starts the animation and timer of the new one.
 * Evidence: Its case table has 9 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x164290; one complete USA placement
 */

/* LEVEL_10.REL:0x164290 */
struct Vec3 {
    float x;
    float y;
    float z;
};

struct Vars {
    float x;
    float z;
};

struct Data {
    char pad00[0x50];
    float timer;
};

struct Moby {
    char pad00[0x20];
    struct Vec3 forward;
    char pad2C[4];
    struct Vec3 position;
    char pad3C[9];
    unsigned char state;
    char pad46[0xE];
    struct Vars *vars;
    struct Data *data;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

extern char *D_001FCFAC;
extern void func_164040(struct Moby *moby);
extern int func_030D70(struct Vars *vars, struct Vec3 *position, int flag);
extern void func_1651D8(struct Moby *moby, int animation, float blend);
extern void func_07D358(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern void func_165008(struct Moby *moby);
extern void func_1E0240(struct Moby *moby, int effect, int c, float scale);
extern void func_0745B8(struct Moby *moby);

static inline void Copy(struct Vec3 *out, struct Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void SetTarget(struct Vars *vars, float x, float z)
{
    vars->x = x;
    vars->z = z;
}

static inline void AddScaled(struct Vec3 *p, struct Vec3 *v, float k)
{
    p->x += v->x * k;
    p->y += v->y * k;
    p->z += v->z * k;
}

void func_164290(struct Moby *moby, unsigned char state)
{
    struct Vars *vars = moby->vars;
    struct Data *data = moby->data;
    struct Vec3 position;

    switch (moby->state) {
    case 0:
        func_164040(moby);
        break;
    case 5:
        data->timer = 60.0f;
        break;
    }
    switch (state) {
    case 1:
        Copy(&position, &moby->position);
        AddScaled(&position, &moby->forward, 10.0f);
        func_030D70(vars, &position, 0);
        SetTarget(vars, position.x, position.z);
        moby->timer = 90.0f;
        func_1651D8(moby, 3, 0.15f);
        break;
    case 2:
        func_1651D8(moby, 0, 0.15f);
        break;
    case 3:
        func_07D358(moby, 3, 0.15f, 0, 1, 0.0f);
        break;
    case 4:
        func_1651D8(moby, 10, 0.15f);
        break;
    case 5:
        func_1651D8(moby, 5, 0.0f);
        func_165008(moby);
        break;
    case 6:
        func_1651D8(moby, 1, 0.15f);
        break;
    case 7:
        moby->flags |= 0x408;
        func_1651D8(moby, 7, 0.0f);
        break;
    case 8:
        func_1651D8(moby, 9, 0.0f);
        break;
    case 9:
        func_1E0240(moby, *(int *)(D_001FCFAC + 0x1373C), 21, 0.2f);
        func_0745B8(moby);
        break;
    }
    moby->state = state;
}

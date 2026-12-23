/* RAC5 role
 * Symbol: func_1AA230
 * Name: Teleporter_Update
 * Kind: descriptive
 * Subsystem: Moby / Teleporter
 * Confidence: high
 * Behavior: Per-frame update of a teleporter. State 0 waits until the player
 *   enters its volume or a clock window opens, state 1 waits for the player to
 *   stand on the pad, and state 2 shows a text and waits for the button.
 *   States 3 to 5 start the beam effect, blend out and fire the trigger that
 *   moves the player, and states 6 and 7 play the arrival effect and give the
 *   control back. Leaving the clock window hides the object and updates its
 *   flags in the collision grid.
 * Evidence: The class callback table names this function as the update slot
 *   of Teleporter. func_0810E8 tests a point against a volume, func_12B448 and
 *   func_0B2758 show a text, func_084868 returns the pad record, func_072210
 *   and func_0723B8 start and stop an effect, func_072418 spawns the beam, and
 *   func_019C98 sets a trigger. The names of the single states follow from
 *   these calls.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1AA230; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1AA230 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x0C];
    int w0C;
    int w10;
    int w14;
    char pad18[0x1C];
} Shape;

typedef struct {
    char pad00[4];
    Shape *shapes;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct {
    char pad00[8];
    unsigned short bits;
    char pad0A[6];
} GridEntry;

typedef struct {
    char pad00[0x64];
    GridEntry *entries;
} Pool;

typedef struct {
    char pad00[8];
    float speed;
} Motion;

typedef struct {
    char pad00[4];
    int enterText;
    int returnText;
    int mission;
} Setup;

typedef struct {
    unsigned short id;
    char pad02;
    unsigned char grid;
    char pad04[4];
    Setup *setup;
} State;

typedef struct {
    struct Moby *beam;
    struct Moby *target;
    void *volume;
    char pad0C[4];
    int trigger;
    unsigned char visible;
} Vars;

typedef struct Moby {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Model *model;
    unsigned char shape;
    unsigned char state;
    char pad46[2];
    Motion *motion;
    char pad4C[8];
    Vars *vars;
    State *data;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
    char pad74[0xF4];
    int riding;
} Moby;

typedef struct {
    char pad00[4];
    int held;
} Pad;

typedef struct {
    char pad00[0x24];
    int screen;
} Game;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    unsigned int color;
    float fadeTime;
    float holdTime;
} BeamTuning;

extern Moby D_0021C8C0;
extern Pool D_00216E78[];
extern Game *D_001DDDAC;
extern Sound *D_001F2B54;
extern char D_0037FE98[];
extern char D_0037FE38[];
extern char D_00210B40[];
extern BeamTuning D_00210B58;
extern Vec3 D_00201A88;

extern int func_0810E8(void *volume, Vec3 *point);
extern void func_026488(int mission, unsigned char set, unsigned char clear);
extern long func_1AA140(Moby *moby);
extern void func_1AABD8(Moby *moby);
extern Moby *func_04A350(Moby *player);
extern char *func_12B448(int text);
extern void func_0B2758(int slot, char *text, int a, int b);
extern unsigned int func_0B22E8(unsigned int slot);
extern Pad *func_084868(int mask);
extern int func_067780(Moby *player);
extern void func_067640(Moby *player, int flag);
extern void func_072210(char *effect, char *tuning, Vec3 *pos, Moby *moby, Moby *owner);
extern void func_0847A0(unsigned int mode);
extern void func_0795D8(Moby *moby, unsigned int animation, float start);
extern void func_072418(BeamTuning *tuning, Moby *moby, int mode, Vec3 *first, Vec3 *second);
extern void func_038580(int mode);
extern void func_0723B8(char *effect);
extern int func_019C98(int trigger, int value);
extern void func_07D450(Moby *moby, Sound *sound, void **handle, int loop, int a, int b, unsigned char priority, int c,
                        float volume, float pitch, float near, float far);
extern void func_1AA888(float height, Moby *moby);

static __inline__ unsigned int ProxyBits(Moby *moby)
{
    Model *model = moby->model;
    Shape *shape = model->shapes + moby->shape;
    unsigned int base = moby->flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int bits = base | 0x81;

    if (shape->w0C == 0)
        bits = alt;
    if (shape->w10)
        bits |= 0x100;
    if (shape->w14)
        bits |= 0x200;
    if (model->kind == 1)
        bits |= 0x800;
    if (((unsigned int)moby->flags >> 3) & 1)
        bits |= 0x400;
    return bits;
}

static __inline__ GridEntry *GetEntry(State *data)
{
    return &D_00216E78[data->grid].entries[data->id];
}

static __inline__ void RefreshProxy(Moby *moby)
{
    unsigned int bits = ProxyBits(moby);
    State *data = moby->data;

    if (data->id != 0xFFFF)
        GetEntry(data)->bits = bits;
}

static __inline__ float FlatDistanceSquared(Vec3 *a, Vec3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ void Vec3_Copy(Vec3 *r, Vec3 *a)
{
    r->x = a->x;
    r->y = a->y;
    r->z = a->z;
}

static __inline__ void Vec3_Raise(Vec3 *r, Vec3 *a, float height)
{
    r->x = a->x;
    r->y = a->y + height;
    r->z = a->z;
}

static __inline__ void SetState(Moby *moby, unsigned char state, float time)
{
    moby->state = state;
    moby->timer = time;
}

static __inline__ void PlaySound(Moby *moby, Sound *sound, void **handle, int loop, int priority)
{
    if (sound)
        func_07D450(moby, sound, handle, loop, 0, 0, priority, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

void func_1AA230(Moby *moby, float delta)
{
    Vars *vars = moby->vars;
    State *data = moby->data;
    Moby *player = &D_0021C8C0;
    Vec3 point;

    switch (moby->state) {
    case 0:
        if (vars->volume && func_0810E8(vars->volume, &player->pos)) {
            func_026488(data->setup->mission, 1, 0xFF);
            moby->state = 1;
            func_1AABD8(moby);
        } else if (vars->visible && func_1AA140(moby)) {
            moby->state = 1;
            func_1AABD8(moby);
        }
        break;
    case 1:
        if (func_04A350(&D_0021C8C0) == moby && FlatDistanceSquared(&D_0021C8C0.pos, &moby->pos) < 0.25f) {
            moby->state = 2;
        } else if (vars->visible && !func_1AA140(moby)) {
            moby->state = 0;
            moby->flags |= 0x20;
            RefreshProxy(moby);
        }
        break;
    case 2: {
        unsigned int answer;
        int held;

        func_0B2758(1, func_12B448(vars->target && vars->target->state ? data->setup->returnText : data->setup->enterText),
                    0, 0);
        answer = func_0B22E8(0);
        if (func_04A350(&D_0021C8C0) != moby || FlatDistanceSquared(&D_0021C8C0.pos, &moby->pos) > 0.25f
            || D_0021C8C0.riding) {
            moby->state = 1;
            break;
        }
        if (answer != 1)
            break;
        held = func_084868(1)->held;
        if (D_001DDDAC->screen == 2 ? held & 0x4100 : held & 0x4000)
            break;
        if (func_067780(player))
            func_067640(player, 0);
        SetState(moby, 3, 30.0f);
        Vec3_Raise(&point, &moby->pos, 1.761f);
        func_072210(D_0037FE98, D_00210B40, &point, moby, moby);
        func_0847A0(0);
        func_0795D8(moby, 0, 0.0f);
        if (vars->beam) {
            func_0795D8(vars->beam, 2, 0.0f);
            vars->beam->motion->speed = 0.0f;
        }
        break;
    }
    case 3:
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            func_072418(&D_00210B58, moby, 0, &D_00201A88, 0);
            SetState(moby, 4, D_00210B58.holdTime);
        }
        break;
    case 4:
        moby->timer -= delta;
        if (moby->timer <= 0.0f) {
            func_038580(0);
            SetState(moby, 5, D_00210B58.fadeTime);
            func_0723B8(D_0037FE98);
            if (vars->trigger != -1)
                func_019C98(vars->trigger, 1);
        }
        break;
    case 6:
        if (moby->timer == 28.0f)
            PlaySound(moby, D_001F2B54, 0, 0, 0);
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            Vec3_Copy(&point, &moby->pos);
            point.y += 3.0f;
            func_072418(&D_00210B58, moby, 1, &D_00201A88, &point);
            SetState(moby, 7, D_00210B58.holdTime + D_00210B58.fadeTime);
        }
        break;
    case 7:
        moby->timer -= delta;
        if (moby->timer <= 0.0f) {
            int mission;

            func_038580(1);
            func_0795D8(moby, 2, 0.0f);
            func_0847A0(2);
            moby->state = 1;
            mission = data->setup->mission;
            func_0723B8(D_0037FE38);
            if (mission != 0x400)
                func_026488(mission, 1, 0xFF);
        }
        break;
    case 5:
        moby->timer -= delta;
        if (moby->timer <= 0.0f) {
            moby->state = 1;
            func_0795D8(moby, 2, 0.0f);
            if (vars->target && vars->target->state)
                func_1AA888(player->pos.y - moby->pos.y, vars->target);
            else if (vars->beam)
                func_1AA888(player->pos.y - moby->pos.y, vars->beam);
        }
        break;
    }
}

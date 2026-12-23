/* RAC5 role
 * Symbol: func_1C4CF0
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
 *   of Teleporter. func_084D08 tests a point against a volume, func_130310 and
 *   func_0B6680 show a text, func_088218 returns the pad record, func_075DA8
 *   and func_075F50 start and stop an effect, func_075FB0 spawns the beam, and
 *   func_019F28 sets a trigger. The names of the single states follow from
 *   these calls.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1C4CF0; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1C4CF0 */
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

extern Moby D_0023E540;
extern Pool D_00238AF8[];
extern Game *D_001FCFAC;
extern Sound *D_00211CA4;
extern char D_003A1D80[];
extern char D_003A1D20[];
extern char D_00232190[];
extern BeamTuning D_002321A8;
extern Vec3 D_00220E08;

extern int func_084D08(void *volume, Vec3 *point);
extern void func_026D60(int mission, unsigned char set, unsigned char clear);
extern long func_1C4C00(Moby *moby);
extern void func_1C5698(Moby *moby);
extern Moby *func_04C518(Moby *player);
extern char *func_130310(int text);
extern void func_0B6680(int slot, char *text, int a, int b);
extern unsigned int func_0B6210(unsigned int slot);
extern Pad *func_088218(int mask);
extern int func_0699B0(Moby *player);
extern void func_069870(Moby *player, int flag);
extern void func_075DA8(char *effect, char *tuning, Vec3 *pos, Moby *moby, Moby *owner);
extern void func_088150(unsigned int mode);
extern void func_07D188(Moby *moby, unsigned int animation, float start);
extern void func_075FB0(BeamTuning *tuning, Moby *moby, int mode, Vec3 *first, Vec3 *second);
extern void func_03A7A8(int mode);
extern void func_075F50(char *effect);
extern int func_019F28(int trigger, int value);
extern void func_081000(Moby *moby, Sound *sound, void **handle, int loop, int a, int b, unsigned char priority, int c,
                        float volume, float pitch, float near, float far);
extern void func_1C5348(float height, Moby *moby);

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
    return &D_00238AF8[data->grid].entries[data->id];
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
        func_081000(moby, sound, handle, loop, 0, 0, priority, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

void func_1C4CF0(Moby *moby, float delta)
{
    Vars *vars = moby->vars;
    State *data = moby->data;
    Moby *player = &D_0023E540;
    Vec3 point;

    switch (moby->state) {
    case 0:
        if (vars->volume && func_084D08(vars->volume, &player->pos)) {
            func_026D60(data->setup->mission, 1, 0xFF);
            moby->state = 1;
            func_1C5698(moby);
        } else if (vars->visible && func_1C4C00(moby)) {
            moby->state = 1;
            func_1C5698(moby);
        }
        break;
    case 1:
        if (func_04C518(&D_0023E540) == moby && FlatDistanceSquared(&D_0023E540.pos, &moby->pos) < 0.25f) {
            moby->state = 2;
        } else if (vars->visible && !func_1C4C00(moby)) {
            moby->state = 0;
            moby->flags |= 0x20;
            RefreshProxy(moby);
        }
        break;
    case 2: {
        unsigned int answer;
        int held;

        func_0B6680(1, func_130310(vars->target && vars->target->state ? data->setup->returnText : data->setup->enterText),
                    0, 0);
        answer = func_0B6210(0);
        if (func_04C518(&D_0023E540) != moby || FlatDistanceSquared(&D_0023E540.pos, &moby->pos) > 0.25f
            || D_0023E540.riding) {
            moby->state = 1;
            break;
        }
        if (answer != 1)
            break;
        held = func_088218(1)->held;
        if (D_001FCFAC->screen == 2 ? held & 0x4100 : held & 0x4000)
            break;
        if (func_0699B0(player))
            func_069870(player, 0);
        SetState(moby, 3, 30.0f);
        Vec3_Raise(&point, &moby->pos, 1.761f);
        func_075DA8(D_003A1D80, D_00232190, &point, moby, moby);
        func_088150(0);
        func_07D188(moby, 0, 0.0f);
        if (vars->beam) {
            func_07D188(vars->beam, 2, 0.0f);
            vars->beam->motion->speed = 0.0f;
        }
        break;
    }
    case 3:
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            func_075FB0(&D_002321A8, moby, 0, &D_00220E08, 0);
            SetState(moby, 4, D_002321A8.holdTime);
        }
        break;
    case 4:
        moby->timer -= delta;
        if (moby->timer <= 0.0f) {
            func_03A7A8(0);
            SetState(moby, 5, D_002321A8.fadeTime);
            func_075F50(D_003A1D80);
            if (vars->trigger != -1)
                func_019F28(vars->trigger, 1);
        }
        break;
    case 6:
        if (moby->timer == 28.0f)
            PlaySound(moby, D_00211CA4, 0, 0, 0);
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            Vec3_Copy(&point, &moby->pos);
            point.y += 3.0f;
            func_075FB0(&D_002321A8, moby, 1, &D_00220E08, &point);
            SetState(moby, 7, D_002321A8.holdTime + D_002321A8.fadeTime);
        }
        break;
    case 7:
        moby->timer -= delta;
        if (moby->timer <= 0.0f) {
            int mission;

            func_03A7A8(1);
            func_07D188(moby, 2, 0.0f);
            func_088150(2);
            moby->state = 1;
            mission = data->setup->mission;
            func_075F50(D_003A1D20);
            if (mission != 0x400)
                func_026D60(mission, 1, 0xFF);
        }
        break;
    case 5:
        moby->timer -= delta;
        if (moby->timer <= 0.0f) {
            moby->state = 1;
            func_07D188(moby, 2, 0.0f);
            if (vars->target && vars->target->state)
                func_1C5348(player->pos.y - moby->pos.y, vars->target);
            else if (vars->beam)
                func_1C5348(player->pos.y - moby->pos.y, vars->beam);
        }
        break;
    }
}

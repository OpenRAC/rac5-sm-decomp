/* RAC5 role
 * Symbol: func_1CA328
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
 *   of Teleporter. func_087C38 tests a point against a volume, func_13E930 and
 *   func_0BAB98 show a text, func_08B148 returns the pad record, func_077CA0
 *   and func_077E48 start and stop an effect, func_077EA8 spawns the beam, and
 *   func_01A528 sets a trigger. The names of the single states follow from
 *   these calls.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1CA328; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1CA328 */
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

extern Moby D_0024F950;
extern Pool D_00249EF8[];
extern Game *D_0020D12C;
extern Sound *D_002226A4;
extern char D_003B3A40[];
extern char D_003B39E0[];
extern char D_00242320[];
extern BeamTuning D_00242338;
extern Vec3 D_00231808;

extern int func_087C38(void *volume, Vec3 *point);
extern void func_027110(int mission, unsigned char set, unsigned char clear);
extern long func_1CA238(Moby *moby);
extern void func_1CACD0(Moby *moby);
extern Moby *func_04F620(Moby *player);
extern char *func_13E930(int text);
extern void func_0BAB98(int slot, char *text, int a, int b);
extern unsigned int func_0BA728(unsigned int slot);
extern Pad *func_08B148(int mask);
extern int func_06C5E8(Moby *player);
extern void func_06C4A8(Moby *player, int flag);
extern void func_077CA0(char *effect, char *tuning, Vec3 *pos, Moby *moby, Moby *owner);
extern void func_08B080(unsigned int mode);
extern void func_07FFB8(Moby *moby, unsigned int animation, float start);
extern void func_077EA8(BeamTuning *tuning, Moby *moby, int mode, Vec3 *first, Vec3 *second);
extern void func_03DAC0(int mode);
extern void func_077E48(char *effect);
extern int func_01A528(int trigger, int value);
extern void func_083E30(Moby *moby, Sound *sound, void **handle, int loop, int a, int b, unsigned char priority, int c,
                        float volume, float pitch, float near, float far);
extern void func_1CA980(float height, Moby *moby);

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
    return &D_00249EF8[data->grid].entries[data->id];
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
        func_083E30(moby, sound, handle, loop, 0, 0, priority, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

void func_1CA328(Moby *moby, float delta)
{
    Vars *vars = moby->vars;
    State *data = moby->data;
    Moby *player = &D_0024F950;
    Vec3 point;

    switch (moby->state) {
    case 0:
        if (vars->volume && func_087C38(vars->volume, &player->pos)) {
            func_027110(data->setup->mission, 1, 0xFF);
            moby->state = 1;
            func_1CACD0(moby);
        } else if (vars->visible && func_1CA238(moby)) {
            moby->state = 1;
            func_1CACD0(moby);
        }
        break;
    case 1:
        if (func_04F620(&D_0024F950) == moby && FlatDistanceSquared(&D_0024F950.pos, &moby->pos) < 0.25f) {
            moby->state = 2;
        } else if (vars->visible && !func_1CA238(moby)) {
            moby->state = 0;
            moby->flags |= 0x20;
            RefreshProxy(moby);
        }
        break;
    case 2: {
        unsigned int answer;
        int held;

        func_0BAB98(1, func_13E930(vars->target && vars->target->state ? data->setup->returnText : data->setup->enterText),
                    0, 0);
        answer = func_0BA728(0);
        if (func_04F620(&D_0024F950) != moby || FlatDistanceSquared(&D_0024F950.pos, &moby->pos) > 0.25f
            || D_0024F950.riding) {
            moby->state = 1;
            break;
        }
        if (answer != 1)
            break;
        held = func_08B148(1)->held;
        if (D_0020D12C->screen == 2 ? held & 0x4100 : held & 0x4000)
            break;
        if (func_06C5E8(player))
            func_06C4A8(player, 0);
        SetState(moby, 3, 30.0f);
        Vec3_Raise(&point, &moby->pos, 1.761f);
        func_077CA0(D_003B3A40, D_00242320, &point, moby, moby);
        func_08B080(0);
        func_07FFB8(moby, 0, 0.0f);
        if (vars->beam) {
            func_07FFB8(vars->beam, 2, 0.0f);
            vars->beam->motion->speed = 0.0f;
        }
        break;
    }
    case 3:
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            func_077EA8(&D_00242338, moby, 0, &D_00231808, 0);
            SetState(moby, 4, D_00242338.holdTime);
        }
        break;
    case 4:
        moby->timer -= delta;
        if (moby->timer <= 0.0f) {
            func_03DAC0(0);
            SetState(moby, 5, D_00242338.fadeTime);
            func_077E48(D_003B3A40);
            if (vars->trigger != -1)
                func_01A528(vars->trigger, 1);
        }
        break;
    case 6:
        if (moby->timer == 28.0f)
            PlaySound(moby, D_002226A4, 0, 0, 0);
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            Vec3_Copy(&point, &moby->pos);
            point.y += 3.0f;
            func_077EA8(&D_00242338, moby, 1, &D_00231808, &point);
            SetState(moby, 7, D_00242338.holdTime + D_00242338.fadeTime);
        }
        break;
    case 7:
        moby->timer -= delta;
        if (moby->timer <= 0.0f) {
            int mission;

            func_03DAC0(1);
            func_07FFB8(moby, 2, 0.0f);
            func_08B080(2);
            moby->state = 1;
            mission = data->setup->mission;
            func_077E48(D_003B39E0);
            if (mission != 0x400)
                func_027110(mission, 1, 0xFF);
        }
        break;
    case 5:
        moby->timer -= delta;
        if (moby->timer <= 0.0f) {
            moby->state = 1;
            func_07FFB8(moby, 2, 0.0f);
            if (vars->target && vars->target->state)
                func_1CA980(player->pos.y - moby->pos.y, vars->target);
            else if (vars->beam)
                func_1CA980(player->pos.y - moby->pos.y, vars->beam);
        }
        break;
    }
}

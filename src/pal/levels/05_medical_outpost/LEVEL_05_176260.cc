/* RAC5 role
 * Symbol: func_176260
 * Name: LaserTracerDraw
 * Kind: descriptive
 * Subsystem: Weapons / Laser Tracer
 * Confidence: high
 * Behavior: Draws the laser tracer of a player for one frame. It places the
 *   muzzle point, builds the frame of the beam from the camera, from the hit
 *   normal or from the hand, and emits muzzle sparks when asked. By the mode
 *   of the gadget it extends the beam and picks its draw strength, draws the
 *   beam, a glow at both ends and a screen tint that fade with the strength,
 *   and at the higher upgrade a trail behind the gadget. Returns nothing.
 * Evidence: The activation code LEVEL_01:0x1841D0 installs this body as the
 *   draw handler of the object whose update is the accepted
 *   LaserTracer::update. func_0235C0 returns the gadget record of kind 11, the
 *   tuning records at D_00381CD0 are the same 0x250 byte records, func_102730
 *   writes the trail quads and func_1736E0 draws the rings. The meaning of the
 *   single modes is inferred from what they draw.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x1775D0
 */

/* LEVEL_05.REL:0x1775D0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec3 rows[3];
} Matrix3;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad00[0xF8];
    int team;
    char padFC[0x4A0];
    Matrix *hand;
} Player;

typedef struct {
    char pad00[0x30];
} Pose;

typedef struct {
    Pose poses[1];
    Vec3 previousPosition;
    Vec3 previousDirection;
    Vec3 position;
    Vec3 direction;
    float phases[2];
} Trail;

typedef struct {
    Player *player;
    int state;
    float timer;
    unsigned char sparks;
    char pad0D[0xF];
    unsigned char hit;
    char pad1D[3];
    Vec3 normal;
    char pad2C[0x18];
    char beam[0x74];
    Matrix3 frame;
    Vec3 muzzle;
    float length;
    char padEC[0xA4];
    float strength;
    float width;
    Vec3 back;
    Vec3 right;
    Vec3 down;
    Vec3 origin;
    Trail trail;
    char output[0x30];
} State;

typedef struct {
    Matrix matrix;
    char pad40[6];
    unsigned char mode;
    char pad47[0x11];
    State *state;
} Gadget;

typedef struct {
    char pad00[0x3C];
    int level;
    int trail;
    char pad44[8];
    unsigned char wide;
    unsigned char split;
} GadgetInfo;

typedef struct {
    unsigned int color;
    float low;
    float high;
} Glow;

typedef struct {
    float width;
    float length;
    char pad08[0x1F8];
    unsigned int tint;
    Glow start;
    Glow end;
    int flags;
    float trailScale;
    char pad224[0x2C];
} BeamSettings;

typedef struct {
    char pad00[8];
    float width;
    float grow;
    char header[0x190];
} TrailSettings;

extern "C" {
extern TrailSettings D_001F7358;
extern const Vec3 D_0020FD08;
extern const Vec3 D_0020FD18;
extern const Vec3 D_0020FDC0;
extern BeamSettings D_00381CD0[4];
extern TrailSettings D_00382610;

extern GadgetInfo *func_0235C0(int gadget, int team);
extern int func_0687E8(Player *player);
extern Matrix *func_068AD8(Player *player);
extern void func_098518(int x0, int y0, int x1, int y1, int z, unsigned int color, unsigned int blend);
extern void func_0EBC08(unsigned int index, Vec3 *position, Vec3 *velocity, float scale);
extern int func_102730(int output, Trail *trail, char *header, int count, Vec3 *up, Vec3 *right, Vec3 *direction, Vec3 *origin, float scale);
extern void func_11F858(Matrix3 *out, Matrix *in);
extern void func_11F8B8(Matrix3 *out, Matrix *in);
extern void func_1216B0(Vec3 *out, Vec3 *matrix, const Vec3 *in);
extern void func_121920(Vec3 *out, Matrix *matrix, const Vec3 *in);
extern void func_122F80(Vec3 *up, Vec3 *left, Vec3 *forward);
extern void func_124308(Matrix3 *out, Matrix3 *a, Matrix *b);
extern void func_1245E8(Matrix3 *out, void *unused, Matrix *in, float x, float y, float z);
extern void func_1708A8(Gadget *gadget, char *beam, BeamSettings *settings, int wide, int split);
extern void func_1721E8(Gadget *gadget, char *beam, BeamSettings *settings, Matrix *hand, int hidden, int wide, int detached, float phase, float strength);
extern void func_1736E0(State *state, BeamSettings *settings);
extern void func_175838(Gadget *gadget, BeamSettings *settings);
extern void func_176150(Vec3 *position, unsigned int color, float from, float to, float fraction);
extern void func_1D8428(Trail *trail, TrailSettings *settings, float strength, char *output);
extern int func_1D85C8(int count);
extern void func_1D85E8(TrailSettings *settings, int count);
void func_176260(Gadget *gadget);
}

template <class T> inline const T &Min(const T &a, const T &b)
{
    return a < b ? a : b;
}

inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

inline void Copy(Vec3 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

inline void Negate(Vec3 *out, const Vec4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

inline void Add(Vec3 *out, const Vec4 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

inline void PointAlong(Vec3 *out, const Vec3 *from, const Vec3 *direction, float distance)
{
    out->x = from->x + direction->x * distance;
    out->y = from->y + direction->y * distance;
    out->z = from->z + direction->z * distance;
}

inline void LookAlong(Matrix3 *out, Vec3 *forward)
{
    func_122F80(&out->rows[0], &out->rows[1], forward);
    Copy(&out->rows[2], forward);
}

inline BeamSettings *GetSettings(int level)
{
    int limit = 3;

    if (level < 3)
        limit = level;
    return &D_00381CD0[limit];
}

inline float GetLength(const State *state, float extra)
{
    return state->length + extra;
}

inline bool IsHit(const State *state)
{
    return state->hit;
}

inline bool IsSplit(const GadgetInfo *info)
{
    return info->split;
}

inline bool HasTrail(const GadgetInfo *info)
{
    return info->trail;
}

void func_176260(Gadget *gadget)
{
    State *state = gadget->state;
    Player *player = state->player;
    GadgetInfo *info = func_0235C0(11, player->team);
    BeamSettings *settings = GetSettings(info->level);
    int detached;
    int wide;
    int hidden;
    float phase;
    float strength;

    func_175838(gadget, settings);
    detached = func_0687E8(player);
    func_121920(&state->muzzle, &gadget->matrix, &D_0020FD08);
    if (detached) {
        Matrix *camera = func_068AD8(player);

        func_11F8B8(&state->frame, camera);
        func_1245E8(&state->frame, 0, camera, D_0020FD18.x, D_0020FD18.y, D_0020FD18.z);
    } else if (IsHit(state)) {
        Matrix3 surface;

        LookAlong(&surface, &state->normal);
        func_124308(&state->frame, &surface, player->hand);
    } else {
        func_11F858(&state->frame, player->hand);
    }
    if (state->sparks)
        func_0EBC08(18, &state->muzzle, &state->frame.rows[2], 0.5f);
    wide = info->wide != 0;
    switch (gadget->mode) {
    case 0:
        phase = 0.0f;
        hidden = 0;
        break;
    case 1:
        phase = state->strength;
        hidden = 0;
        break;
    case 2: {
        int split = IsSplit(info);

        phase = 1.0f;
        state->length = Min(GetLength(state, (2.0f * STEP)), settings->length);
        func_1708A8(gadget, state->beam, settings, wide, split);
        break;
    }
    case 3:
        phase = state->strength;
        hidden = 0;
        break;
    }
    func_1721E8(gadget, state->beam, settings, player->hand, hidden, wide, detached, phase, state->strength);
    strength = state->strength;
    if (strength != 0.0f) {
        if (settings->start.color)
            func_176150(&state->muzzle, settings->start.color, settings->start.low, settings->start.high, strength);
        if (settings->end.color) {
            Vec3 end;

            PointAlong(&end, &state->muzzle, &state->frame.rows[2], GetLength(state, -1.0f));
            func_176150(&end, settings->end.color, settings->end.low, settings->end.high, strength);
        }
        if (settings->tint) {
            unsigned int tint = settings->tint;
            float white = (1.0f - strength) * 255.0f;
            float red = white + (255.0f - (tint & 0xFF)) * strength;
            float green = white + (255.0f - ((tint >> 8) & 0xFF)) * strength;
            float blue = white + (255.0f - ((tint >> 16) & 0xFF)) * strength;

            func_098518(0, 0, 0x200, 0x1A0, 0xFFFFFF, 0xFF000000 | ((int)blue << 16) | ((int)green << 8) | (int)red, 0xB7FC0148);
        }
    }
    if (HasTrail(info) && state->timer < 0.0f) {
        TrailSettings *trail;
        int output;
        float amount = settings->trailScale * state->width * strength;

        Negate(&state->back, &gadget->matrix.forward);
        Copy(&state->right, &gadget->matrix.right);
        Negate(&state->down, &gadget->matrix.up);
        func_1216B0(&state->origin, &state->back, &D_0020FDC0);
        Add(&state->origin, &gadget->matrix.position);
        Copy(&state->trail.previousPosition, &state->origin);
        Copy(&state->trail.previousDirection, &state->down);
        Copy(&state->trail.position, &state->origin);
        Copy(&state->trail.direction, &state->down);
        func_1D8428(&state->trail, &D_001F7358, amount, state->output);
        trail = detached ? &D_00382610 : &D_001F7358;
        output = func_1D85C8(1);
        if (output) {
            func_102730(output, &state->trail, trail->header, 2, &state->back, &state->right, &state->down, &state->trail.position, trail->width + trail->grow * amount);
            func_1D85E8(trail, 1);
        }
    }
    func_1736E0(state, settings);
}

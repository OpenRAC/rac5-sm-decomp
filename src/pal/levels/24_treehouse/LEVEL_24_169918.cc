/* RAC5 role
 * Symbol: func_169918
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
 *   LaserTracer::update. func_022400 returns the gadget record of kind 11, the
 *   tuning records at D_0035FFC8 are the same 0x250 byte records, func_0FCC60
 *   writes the trail quads and func_166D98 draws the rings. The meaning of the
 *   single modes is inferred from what they draw.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x16AC40
 */

/* LEVEL_24.REL:0x16AC40 */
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
extern TrailSettings D_001D93C0;
extern const Vec3 D_001F0DA8;
extern const Vec3 D_001F0DB8;
extern const Vec3 D_001F0E60;
extern BeamSettings D_0035FFC8[4];
extern TrailSettings D_00360908;

extern GadgetInfo *func_022400(int gadget, int team);
extern int func_0641D0(Player *player);
extern Matrix *func_0644C0(Player *player);
extern void func_093E10(int x0, int y0, int x1, int y1, int z, unsigned int color, unsigned int blend);
extern void func_0E76D8(unsigned int index, Vec3 *position, Vec3 *velocity, float scale);
extern int func_0FCC60(int output, Trail *trail, char *header, int count, Vec3 *up, Vec3 *right, Vec3 *direction, Vec3 *origin, float scale);
extern void func_119AA0(Matrix3 *out, Matrix *in);
extern void func_119B00(Matrix3 *out, Matrix *in);
extern void func_11B7A0(Vec3 *out, Vec3 *matrix, const Vec3 *in);
extern void func_11BA10(Vec3 *out, Matrix *matrix, const Vec3 *in);
extern void func_11D108(Vec3 *up, Vec3 *left, Vec3 *forward);
extern void func_11E490(Matrix3 *out, Matrix3 *a, Matrix *b);
extern void func_11E770(Matrix3 *out, void *unused, Matrix *in, float x, float y, float z);
extern void func_163F60(Gadget *gadget, char *beam, BeamSettings *settings, int wide, int split);
extern void func_1658A0(Gadget *gadget, char *beam, BeamSettings *settings, Matrix *hand, int hidden, int wide, int detached, float phase, float strength);
extern void func_166D98(State *state, BeamSettings *settings);
extern void func_168EF0(Gadget *gadget, BeamSettings *settings);
extern void func_169808(Vec3 *position, unsigned int color, float from, float to, float fraction);
extern void func_1B9D08(Trail *trail, TrailSettings *settings, float strength, char *output);
extern int func_1B9EA8(int count);
extern void func_1B9EC8(TrailSettings *settings, int count);
void func_169918(Gadget *gadget);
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
    func_11D108(&out->rows[0], &out->rows[1], forward);
    Copy(&out->rows[2], forward);
}

inline BeamSettings *GetSettings(int level)
{
    int limit = 3;

    if (level < 3)
        limit = level;
    return &D_0035FFC8[limit];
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

void func_169918(Gadget *gadget)
{
    State *state = gadget->state;
    Player *player = state->player;
    GadgetInfo *info = func_022400(11, player->team);
    BeamSettings *settings = GetSettings(info->level);
    int detached;
    int wide;
    int hidden;
    float phase;
    float strength;

    func_168EF0(gadget, settings);
    detached = func_0641D0(player);
    func_11BA10(&state->muzzle, &gadget->matrix, &D_001F0DA8);
    if (detached) {
        Matrix *camera = func_0644C0(player);

        func_119B00(&state->frame, camera);
        func_11E770(&state->frame, 0, camera, D_001F0DB8.x, D_001F0DB8.y, D_001F0DB8.z);
    } else if (IsHit(state)) {
        Matrix3 surface;

        LookAlong(&surface, &state->normal);
        func_11E490(&state->frame, &surface, player->hand);
    } else {
        func_119AA0(&state->frame, player->hand);
    }
    if (state->sparks)
        func_0E76D8(18, &state->muzzle, &state->frame.rows[2], 0.5f);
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
        func_163F60(gadget, state->beam, settings, wide, split);
        break;
    }
    case 3:
        phase = state->strength;
        hidden = 0;
        break;
    }
    func_1658A0(gadget, state->beam, settings, player->hand, hidden, wide, detached, phase, state->strength);
    strength = state->strength;
    if (strength != 0.0f) {
        if (settings->start.color)
            func_169808(&state->muzzle, settings->start.color, settings->start.low, settings->start.high, strength);
        if (settings->end.color) {
            Vec3 end;

            PointAlong(&end, &state->muzzle, &state->frame.rows[2], GetLength(state, -1.0f));
            func_169808(&end, settings->end.color, settings->end.low, settings->end.high, strength);
        }
        if (settings->tint) {
            unsigned int tint = settings->tint;
            float white = (1.0f - strength) * 255.0f;
            float red = white + (255.0f - (tint & 0xFF)) * strength;
            float green = white + (255.0f - ((tint >> 8) & 0xFF)) * strength;
            float blue = white + (255.0f - ((tint >> 16) & 0xFF)) * strength;

            func_093E10(0, 0, 0x200, 0x1A0, 0xFFFFFF, 0xFF000000 | ((int)blue << 16) | ((int)green << 8) | (int)red, 0xB7FC0148);
        }
    }
    if (HasTrail(info) && state->timer < 0.0f) {
        TrailSettings *trail;
        int output;
        float amount = settings->trailScale * state->width * strength;

        Negate(&state->back, &gadget->matrix.forward);
        Copy(&state->right, &gadget->matrix.right);
        Negate(&state->down, &gadget->matrix.up);
        func_11B7A0(&state->origin, &state->back, &D_001F0E60);
        Add(&state->origin, &gadget->matrix.position);
        Copy(&state->trail.previousPosition, &state->origin);
        Copy(&state->trail.previousDirection, &state->down);
        Copy(&state->trail.position, &state->origin);
        Copy(&state->trail.direction, &state->down);
        func_1B9D08(&state->trail, &D_001D93C0, amount, state->output);
        trail = detached ? &D_00360908 : &D_001D93C0;
        output = func_1B9EA8(1);
        if (output) {
            func_0FCC60(output, &state->trail, trail->header, 2, &state->back, &state->right, &state->down, &state->trail.position, trail->width + trail->grow * amount);
            func_1B9EC8(trail, 1);
        }
    }
    func_166D98(state, settings);
}

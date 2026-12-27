/* RAC5 role
 * Symbol: func_1C81B8
 * Name: UpdateSproutomaticBeam
 * Kind: descriptive
 * Subsystem: Weapons / Sproutomatic
 * Confidence: medium
 * Behavior: Frame callback of the Sproutomatic. It takes the nozzle position
 *   from joint 7 and a goal at the aim point of the player plus a sixth of the
 *   forward axis, advances the ribbon between them, enabled only while the
 *   byte at 0x46 is 1, updates the attached effect and prepares the ribbon for
 *   drawing. While enabled it also draws four textured bands around the nozzle
 *   in the frame of the player, each with its own radii, height and turning
 *   offset.
 * Evidence: No direct call exists; the accepted activate function of the
 *   class, LEVEL_01:0x1B2E50, stores this address as the callback of the
 *   object. func_06A6F8 is the accepted ribbon update, func_0727F0 the
 *   accepted band drawing function, and the accepted LEVEL_01:0x1B2F38
 *   advances the four offsets from the same table D_00242B78. That the vector
 *   at 0x1B4 of the player record is an aim point is inferred.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1C9738
 */

/* LEVEL_03.REL:0x1C9738 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    float low_radius;
    float high_radius;
    float height;
    unsigned short speed;
    unsigned short u_offset;
} BandSetup;

typedef struct {
    int field_00;
    unsigned short v_offset[4];
} State;

typedef struct {
    char pad_00[0x46];
    unsigned char active;
    char pad_47[0x11];
    State *state;
} Object;

typedef struct {
    char pad_000[0x1B4];
    Vec3 aim;
} Player;

struct Band;
struct Ribbon;

extern struct Band D_00221D80;
extern BandSetup D_00242B78[4];
extern Player D_0024FFC0;
extern struct Ribbon D_003B3490;

extern Matrix *func_039658(void);
extern void func_06A6F8(struct Ribbon *ribbon, void *source, void *goal, int enabled);
extern void func_06A810(struct Ribbon *ribbon);
extern void func_0727F0(struct Band *band, void *transform, float low_radius, float high_radius, float height,
                        unsigned short u_offset, unsigned short v_offset, unsigned int material);
extern void func_07CE78(void *object, float *position, int joint);
extern void func_1C8398(Object *object);

static inline void AddScaled(Vec3 *out, const Vec3 *base, const Vec4 *direction, float scale)
{
    out->x = base->x + direction->x * scale;
    out->y = base->y + direction->y * scale;
    out->z = base->z + direction->z * scale;
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline void SetPosition(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

void func_1C81B8(Object *object)
{
    State *state = object->state;
    Vec3 origin;
    Vec3 goal;
    Player *player;
    Matrix *frame;
    unsigned int i;

    func_07CE78(object, &origin.x, 7);
    player = &D_0024FFC0;
    frame = func_039658();
    AddScaled(&goal, &player->aim, &frame->forward, (0.16666667f * STEP));
    func_06A6F8(&D_003B3490, &origin, &goal, object->active == 1);
    func_1C8398(object);
    func_06A810(&D_003B3490);
    if (object->active == 1) {
        Matrix matrix;

        Copy(&matrix.up, &frame->forward);
        Copy(&matrix.right, &frame->up);
        Copy(&matrix.forward, &frame->right);
        SetPosition(&matrix.position, &origin);
        for (i = 0; i < 4; i++) {
            func_0727F0(&D_00221D80, &matrix, D_00242B78[i].low_radius, D_00242B78[i].high_radius,
                        D_00242B78[i].height, D_00242B78[i].u_offset, state->v_offset[i], 0);
        }
    }
}

/* RAC5 role
 * Symbol: func_1A70D0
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
 *   object. func_068B30 is the accepted ribbon update, func_06F7C0 the
 *   accepted band drawing function, and the accepted LEVEL_01:0x1B2F38
 *   advances the four offsets from the same table D_00215500. That the vector
 *   at 0x1B4 of the player record is an aim point is inferred.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x1A85D8
 */

/* LEVEL_06.REL:0x1A85D8 */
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

extern struct Band D_001F7D70;
extern BandSetup D_00215500[4];
extern Player D_00221EC0;
extern struct Ribbon D_00384DE0;

extern Matrix *func_037B90(void);
extern void func_068B30(struct Ribbon *ribbon, void *source, void *goal, int enabled);
extern void func_068C48(struct Ribbon *ribbon);
extern void func_06F7C0(struct Band *band, void *transform, float low_radius, float high_radius, float height,
                        unsigned short u_offset, unsigned short v_offset, unsigned int material);
extern void func_076C78(void *object, float *position, int joint);
extern void func_1A72B0(Object *object);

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

void func_1A70D0(Object *object)
{
    State *state = object->state;
    Vec3 origin;
    Vec3 goal;
    Player *player;
    Matrix *frame;
    unsigned int i;

    func_076C78(object, &origin.x, 7);
    player = &D_00221EC0;
    frame = func_037B90();
    AddScaled(&goal, &player->aim, &frame->forward, (0.16666667f * STEP));
    func_068B30(&D_00384DE0, &origin, &goal, object->active == 1);
    func_1A72B0(object);
    func_068C48(&D_00384DE0);
    if (object->active == 1) {
        Matrix matrix;

        Copy(&matrix.up, &frame->forward);
        Copy(&matrix.right, &frame->up);
        Copy(&matrix.forward, &frame->right);
        SetPosition(&matrix.position, &origin);
        for (i = 0; i < 4; i++) {
            func_06F7C0(&D_001F7D70, &matrix, D_00215500[i].low_radius, D_00215500[i].high_radius,
                        D_00215500[i].height, D_00215500[i].u_offset, state->v_offset[i], 0);
        }
    }
}

/* RAC5 role
 * Symbol: func_1A6420
 * Name: Mootator_DrawBeam
 * Kind: descriptive
 * Subsystem: Weapons / Mootator
 * Confidence: high
 * Behavior: Draws the beam of the Mootator while the weapon is in mode 1.
 *   The direction is the negated and normalized second axis of the object. The
 *   start is the player's stored muzzle point moved by 0.02 of its velocity,
 *   with length 0.02, or else the transformed muzzle offset, with the length
 *   returned by func_1A7380 for the weapon's range. It stores the start, the
 *   end and the movement of the muzzle in the state, draws the particles, the
 *   beam and the trails, and moves the glow to the start point.
 * Evidence: The activate slot of the Mootator class, at LEVEL_01:0x193BF8,
 *   installs it as the model callback. D_0023AE88 is the range table that the
 *   update slot uses for the target search, and func_1A6728, func_1A6D68,
 *   func_1A6B20 and func_1A73D0 are the four drawing helpers. The condition
 *   behind the player's muzzle byte is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1A6420; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1A6420 */
typedef struct {
    char pad00[0xF8];
    int slot;
    char padFC[0x9E8 - 0xFC];
    unsigned char has_muzzle;
    char pad9E9[3];
    float muzzle[3];
    float muzzle_velocity[3];
} Player;

typedef struct {
    unsigned int color;
    float rate;
    float timer;
    float position[3];
} Glow;

typedef struct {
    Player *player;
    char pad04[0xC];
    float start[3];
    char pad1C[4];
    float end[3];
    char pad2C[4];
    float muzzle[3];
    char pad3C[4];
    float delta[3];
    unsigned char locked;
    char pad4D[0x190 - 0x4D];
    Glow glow;
} State;

typedef struct {
    char pad00[0x10];
    float up[3];
    char pad1C[0x29];
    unsigned char mode;
    char pad46[0x12];
    State *state;
} Mootator;

typedef struct {
    char pad00[0x3C];
    int level;
} WeaponSlot;

extern float D_0023AE88[][8];
extern float D_0023AEC8[3];

extern float sqrtf(float x);
extern WeaponSlot *func_024BF0(int weapon, int slot);
extern void func_128E80(float *out, void *matrix, const float *in);
extern void func_1A6728(Mootator *object, float length);
extern void func_1A6B20(Mootator *object, float length);
extern void func_1A6D68(Mootator *object, const float *direction, float length);
extern unsigned char func_1A7380(Mootator *object, float *length, const float *start, const float *direction, float range);
extern void func_1A73D0(Glow *glow, int level);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(float *out, const float *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
}

static __inline__ void Negate(float *v)
{
    v[0] = -v[0];
    v[1] = -v[1];
    v[2] = -v[2];
}

static __inline__ void Normalize(float *v)
{
    float square = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

static __inline__ void Scale(float *out, const float *in, float scale)
{
    out[0] = in[0] * scale;
    out[1] = in[1] * scale;
    out[2] = in[2] * scale;
}

static __inline__ void Accumulate(float *out, const float *in)
{
    out[0] += in[0];
    out[1] += in[1];
    out[2] += in[2];
}

static __inline__ void AddScaled(float *out, const float *a, const float *b, float scale)
{
    out[0] = a[0] + b[0] * scale;
    out[1] = a[1] + b[1] * scale;
    out[2] = a[2] + b[2] * scale;
}

static __inline__ void Subtract(float *out, const float *a, const float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

void func_1A6420(Mootator *object)
{
    State *state = object->state;
    Player *player = state->player;

    if (object->mode == 1) {
        WeaponSlot *slot = func_024BF0(13, player->slot);
        float start[3];
        float direction[3];
        float length = D_0023AE88[state->locked][slot->level];

        Copy(direction, object->up);
        Negate(direction);
        Normalize(direction);
        if (player->has_muzzle) {
            float step[3];

            Copy(start, player->muzzle);
            Scale(step, player->muzzle_velocity, 0.02f);
            Accumulate(start, step);
            length = 0.02f;
        } else {
            func_128E80(start, object, D_0023AEC8);
            func_1A7380(object, &length, start, direction, D_0023AE88[state->locked][slot->level]);
        }
        Copy(state->start, start);
        AddScaled(state->end, start, direction, length);
        Subtract(state->delta, start, state->muzzle);
        func_1A6728(object, length);
        func_1A6D68(object, direction, length);
        func_1A6B20(object, length);
        Copy(state->glow.position, start);
        state->glow.timer = 8.0f;
        func_1A73D0(&state->glow, slot->level);
    }
}

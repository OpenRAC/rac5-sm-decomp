/* RAC5 role
 * Symbol: func_18A090
 * Name: UpdateBladeTrails
 * Kind: descriptive
 * Subsystem: Weapons / Blade trails
 * Confidence: medium
 * Behavior: Advances the ten trails of a blade by three steps per call,
 *   rotating three small oscillators per trail and handing each new sample to
 *   func_0F8430. While a trail is unsettled its sample swings on an arc; once
 *   the arc crosses zero on the upper side and the blade is in mode 1, the
 *   trail is marked settled and stays at height 0.5. It then appends one
 *   marker per trail to the queue D_003E5BF8 with the last sample position,
 *   the blade and one of two colours.
 * Evidence: Another function of the same object walks the same ten 0x54-byte
 *   trails and appends to the same queue D_003E5BF8. The oscillators are
 *   cosine and sine pairs applied as rotations; which weapon owns the blades
 *   is still unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x18A090; one complete USA placement
 */

/* LEVEL_08.REL:0x18A090 */
typedef struct Blade Blade;

typedef struct {
    float x, y, cosine, sine;
} Oscillator;

typedef struct {
    char history[0x20];
    Oscillator reach;
    Oscillator offset;
    Oscillator arc;
    unsigned char settled;
} Trail;

typedef struct {
    char pad00[4];
    Trail trails[10];
} TrailState;

struct Blade {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x12];
    TrailState *state;
};

typedef struct {
    float x, y, z;
} V3;

typedef struct {
    V3 position;
    float w;
    float tangent_x, tangent_y;
    float strength;
    float time_offset;
} Sample;

typedef struct {
    V3 position;
    Blade *blade;
    unsigned int color;
} Marker;

extern int D_00250B00;
extern Marker D_003E5BF8[];

extern void func_0F8430(Trail *trail, Sample *sample, int flag);

static __inline__ void Advance(Oscillator *o)
{
    float c = o->cosine;
    float s = o->sine;
    float x = o->x;
    float y = o->y;
    float turned;

    turned = c * y + s * x;
    o->x = c * x - s * y;
    y = turned;
    o->y = y;
}

static __inline__ void CopyV3(V3 *d, V3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void AddMarker(int *count, V3 *position, Blade *blade, Trail *trail)
{
    CopyV3(&D_003E5BF8[*count].position, position);
    D_003E5BF8[*count].blade = blade;
    D_003E5BF8[*count].color = trail->settled ? 0xFFB0DFFF : 0xFF80AFFF;
    (*count)++;
}

void func_18A090(Blade *blade)
{
    TrailState *state = blade->state;
    int can_settle = blade->mode == 1;
    float x_offset = -0.25f;
    Sample sample;
    unsigned int i;

    sample.w = 1.0f;
    sample.tangent_x = 0.0f;
    sample.tangent_y = 0.0f;
    for (i = 0; i < 10; i++) {
        Trail *trail = &state->trails[i];
        unsigned int step;

        sample.time_offset = 0.0f;
        for (step = 0; step < 3; step++) {
            if (trail->settled) {
                Advance(&trail->reach);
                Advance(&trail->offset);
                sample.position.x = x_offset + trail->offset.x;
                sample.position.y = trail->reach.x;
                sample.position.z = 0.5f;
                sample.strength = 1.0f;
                func_0F8430(trail, &sample, 0);
            } else {
                float previous = trail->arc.x;
                float reach;
                float x;
                float y;

                Advance(&trail->arc);
                Advance(&trail->reach);
                Advance(&trail->offset);
                reach = trail->reach.x + 0.5f;
                sample.position.x = x_offset + trail->offset.x;
                x = trail->arc.x;
                y = trail->arc.y;
                if (can_settle && y > 0.0f
                    && ((previous >= 0.0f && x <= 0.0f) || (previous <= 0.0f && x >= 0.0f))) {
                    trail->settled = 1;
                    sample.position.y = trail->reach.x;
                    sample.position.z = 0.5f;
                } else {
                    sample.position.y = x * reach;
                    sample.position.z = y * reach;
                }
                sample.strength = 1.0f;
                func_0F8430(trail, &sample, 0);
            }
        }
        AddMarker(&D_00250B00, &sample.position, blade, trail);
        x_offset += 0.055555556f;
    }
}

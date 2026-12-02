/* USA LEVEL_08.REL 0x18A090.
 * Profile pinned linked 884/880 bytes.
 * 185 differing words, starting at +0xC.
 * Next trial. Compare the duplicated call sites and the lifetime of the 32-byte
 * sample and cached trail pointers before changing the loop structure.
 */

typedef struct Blade Blade;

typedef struct {
    float x, y, cosine, sine;
} Oscillator;

typedef struct {
    char trail[0x20];
    Oscillator reach, offset, arc;
    unsigned char settled;
    char pad51[3];
} Trail;

typedef struct {
    char pad4[4];
    Trail trails[10];
} TrailState;

struct Blade {
    char pad45[0x45];
    unsigned char mode;
    char pad58[0x12];
    TrailState *trails;
};

typedef struct {
    float x, y, z;
    float w;
    float tangent_x, tangent_y;
    float strength, time_offset;
} TrailSample;

typedef struct {
    float x, y, z;
    Blade *blade;
    unsigned int color;
} BladeMarker;

extern int D_00250B00;
extern BladeMarker D_003E5BF8[];
extern void func_0F8430(Trail *, TrailSample *, int);

static inline void advance(Oscillator *state)
{
    float x = state->x;
    float y = state->y;

    state->x = state->cosine * x - state->sine * y;
    state->y = state->cosine * y + state->sine * x;
}

void func_18A090(Blade *blade)
{
    TrailState *state = blade->trails;
    int check_crossing = blade->mode == 1;
    float x_offset = -0.25f;
    TrailSample sample;
    unsigned int i;

    sample.w = 1.0f;
    sample.tangent_x = 0.0f;
    sample.tangent_y = 0.0f;
    for (i = 0; i < 10; ++i) {
        Trail *trail = &state->trails[i];
        BladeMarker *marker;
        unsigned int step;

        sample.time_offset = 0.0f;
        for (step = 0; step < 3; ++step) {
            if (trail->settled) {
                advance(&trail->reach);
                advance(&trail->offset);
                sample.x = x_offset + trail->offset.x;
                sample.y = trail->reach.x;
                sample.z = 0.5f;
                sample.strength = 1.0f;
                func_0F8430(trail, &sample, 0);
            } else {
                float old_x = trail->arc.x;
                float reach, x, y;

                advance(&trail->arc);
                advance(&trail->reach);
                advance(&trail->offset);
                sample.x = x_offset + trail->offset.x;
                reach = trail->reach.x + 0.5f;
                x = trail->arc.x;
                y = trail->arc.y;
                if (check_crossing && 0.0f < y
                    && ((0.0f <= old_x && x <= 0.0f)
                        || (old_x <= 0.0f && 0.0f <= x))) {
                    trail->settled = 1;
                    sample.y = trail->reach.x;
                    sample.z = 0.5f;
                } else {
                    sample.z = y * reach;
                    sample.y = x * reach;
                }
                sample.strength = 1.0f;
                func_0F8430(trail, &sample, 0);
            }
        }

        marker = &D_003E5BF8[D_00250B00];
        marker->z = sample.z;
        marker->x = sample.x;
        marker->y = sample.y;
        marker = &D_003E5BF8[D_00250B00];
        marker->blade = blade;
        x_offset += 0.055555556f;
        ++D_00250B00;
        marker->color = trail->settled ? 0xFFB0DFFF : 0xFF80AFFF;
    }
}

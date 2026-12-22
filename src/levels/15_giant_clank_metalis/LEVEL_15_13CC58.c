/* RAC5 role
 * Symbol: func_13CC58
 * Name: Particle_EmitInBox
 * Kind: inferred
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits the requested number of particles, in as many groups as
 *   the pool gives. Each particle gets a random point of a box, moved by the
 *   matrix of the box, the size of its style, a random fade time, an end time
 *   that adds a random hold time, and the style color with its three channels
 *   in reversed order scaled by a random brightness. The six random values of
 *   a particle come from successive steps of the 16807 generator on a float
 *   seed drawn once. The last two arguments, the time of the first emission
 *   and the interval, are not read.
 * Evidence: func_07B5A8 and func_0EABF0 are the placements of the accepted
 *   PAR_Emit and VEC_MulMat4Vec3. The record holds a box minimum and maximum,
 *   a matrix and a style with three value ranges, a color and a size. Which of
 *   the two times is the fade and which the hold is inferred from the sum
 *   only.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x13CC58, LEVEL_21.REL + 0x13CC58; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x13CC58 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Matrix43 Matrix43;

typedef struct {
    float time_min_00;
    float time_max_04;
    float bright_min_08;
    float bright_max_0C;
    float hold_min_10;
    float hold_max_14;
    unsigned int color_18;
    float size_1C;
} Style;

typedef struct {
    Vec3 min_00;
    Vec3 max_0C;
    Matrix43 *matrix_18;
    Style *style_1C;
} Box;

typedef struct {
    float size_00;
    Vec3 position_04;
    unsigned int color_10;
    float fade_14;
    float end_18;
    Style *style_1C;
} Particle;

extern int rand(void);
extern float fabsf(float x);
extern Particle *func_07B5A8(int *count, void *emitter, int requested);
extern void func_0EABF0(Vec3 *out, Matrix43 *m, Vec3 *v);

/* One step of the 16807 minimal random generator, on a float seed. */
static __inline__ float NextSeed(float seed)
{
    float q = (float)(int)(seed * 7.826379260222893e-06f);

    return fabsf((seed - q * 127773.0f) * 16807.0f - q * 2836.0f);
}

void func_13CC58(void *emitter, Box *box, int requested, float start, float interval)
{
    Vec3 local;
    int count;
    Style *style = box->style_1C;
    float x_min = box->min_00.x;
    float x_step = (box->max_0C.x - x_min) * 4.656612873077393e-10f;
    float y_min = box->min_00.y;
    float y_step = (box->max_0C.y - y_min) * 4.656612873077393e-10f;
    float z_min = box->min_00.z;
    float z_step = (box->max_0C.z - z_min) * 4.656612873077393e-10f;
    float time_min = style->time_min_00;
    float time_step = (style->time_max_04 - time_min) * 4.656612873077393e-10f;
    float bright_min = style->bright_min_08;
    float bright_step = (style->bright_max_0C - bright_min) * 4.656612873077393e-10f;
    float hold_min = style->hold_min_10;
    float hold_step = (style->hold_max_14 - hold_min) * 4.656612873077393e-10f;
    float red = (float)(style->color_18 & 0xFF);
    float green = (float)((style->color_18 >> 8) & 0xFF);
    float blue = (float)((style->color_18 >> 16) & 0xFF);
    Matrix43 *matrix = box->matrix_18;
    float size = style->size_1C;
    float seed = (float)rand();

    while (requested > 0) {
        Particle *first = func_07B5A8(&count, emitter, requested);
        Particle *particle;
        Particle *end;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (particle = first; particle != end; particle++) {
            float time;
            float bright;
            float hold;
            float seed_y = NextSeed(seed);
            float seed_z = NextSeed(seed_y);
            float seed_time = NextSeed(seed_z);
            float seed_bright = NextSeed(seed_time);
            float seed_hold = NextSeed(seed_bright);

            local.x = x_min + x_step * seed;
            local.y = y_min + y_step * seed_y;
            local.z = z_min + z_step * seed_z;
            time = time_min + time_step * seed_time;
            bright = bright_min + bright_step * seed_bright;
            hold = hold_min + hold_step * seed_hold;
            seed = seed_hold;
            func_0EABF0(&particle->position_04, matrix, &local);
            particle->size_00 = size;
            particle->fade_14 = time;
            particle->style_1C = style;
            particle->color_10 = ((int)(bright * blue) << 16) | ((int)(bright * green) << 8) | (int)(bright * red);
            particle->end_18 = hold + time;
        }
        requested -= count;
    }
}

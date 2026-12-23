/* RAC5 role
 * Symbol: EmitParticles__FiPC23GCSPAR_StreckBoxEmitteriff
 * Name: EmitParticles
 * Kind: recovered
 * Subsystem: Particles / Streaks
 * Confidence: high
 * Behavior: Emits the requested number of streak particles in batches as
 *   large as the particle system grants, and stops when it grants none. Each
 *   particle starts at a random point of a box, moved by the matrix of the
 *   emitter, and gets a random start value, a random length added to it, and
 *   the emitter color scaled by a random brightness. The last two arguments,
 *   the time of the first emission and the interval, are not read.
 * Evidence: The mangled name gives the emitter class
 *   GCSPAR_StreckBoxEmitter. PAR_Emit__FPiii hands out the 32-byte records and
 *   their number, VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3 places the point,
 *   and MCPTRANS_DREAM_SpeckEmitterUpdate__Fv fills the box and passes the two
 *   unread values. The names of the particle fields follow their use here
 *   only.
 * Scope: SCUS_976.15, BOOT 0x01E74D90, one placement
 */

/* USA boot 0x01E74D90, 1132 bytes. */
typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float m[12];
} MATRIX43;

typedef struct {
    float start_min;
    float start_max;
    float brightness_min;
    float brightness_max;
    float length_min;
    float length_max;
    unsigned int color;
    float life;
} StreckParameters;

typedef struct {
    VEC3 low;
    VEC3 high;
    const MATRIX43 *matrix;
    const StreckParameters *parameters;
} GCSPAR_StreckBoxEmitter;

typedef struct {
    float life;
    VEC3 position;
    unsigned int color;
    float start;
    float end;
    const StreckParameters *parameters;
} StreckParticle;

extern int rand(void);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(void *granted, int system, int count);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *matrix, const VEC3 *in);

static inline float NextRandom(float seed)
{
    float quotient = (float)(int)(seed * 7.826379260222893e-06f);

    return fabsf((seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

void EmitParticles__FiPC23GCSPAR_StreckBoxEmitteriff(int system, const GCSPAR_StreckBoxEmitter *emitter, int count, float age, float interval)
{
    const StreckParameters *parameters = emitter->parameters;
    float x = emitter->low.x;
    float x_range = (emitter->high.x - emitter->low.x) * 4.656612873077393e-10f;
    float y = emitter->low.y;
    float y_range = (emitter->high.y - emitter->low.y) * 4.656612873077393e-10f;
    float z = emitter->low.z;
    float z_range = (emitter->high.z - emitter->low.z) * 4.656612873077393e-10f;
    float start = parameters->start_min;
    float start_range = (parameters->start_max - parameters->start_min) * 4.656612873077393e-10f;
    float brightness = parameters->brightness_min;
    float brightness_range = (parameters->brightness_max - parameters->brightness_min) * 4.656612873077393e-10f;
    float length = parameters->length_min;
    float length_range = (parameters->length_max - parameters->length_min) * 4.656612873077393e-10f;
    float red = (float)(parameters->color & 0xFF);
    float green = (float)((parameters->color >> 8) & 0xFF);
    float blue = (float)((parameters->color >> 16) & 0xFF);
    const MATRIX43 *matrix = emitter->matrix;
    float life = parameters->life;
    float seed = (float)rand();
    int granted;

    while (count > 0) {
        StreckParticle *particles = PAR_Emit__FPiii(&granted, system, count);
        StreckParticle *particle;
        StreckParticle *end;

        if (granted == 0)
            break;
        end = particles + granted;
        for (particle = particles; particle != end; particle++) {
            VEC3 position;
            float from;
            float bright;
            float extent;
            float random1 = NextRandom(seed);
            float random2 = NextRandom(random1);
            float random3 = NextRandom(random2);
            float random4 = NextRandom(random3);
            float random5 = NextRandom(random4);

            position.x = x + x_range * seed;
            position.y = y + y_range * random1;
            position.z = z + z_range * random2;
            from = start + start_range * random3;
            bright = brightness + brightness_range * random4;
            extent = length + length_range * random5;
            seed = random5;
            VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&particle->position, matrix, &position);
            particle->life = life;
            particle->color = ((int)(bright * blue) << 16) | ((int)(bright * green) << 8) | (int)(bright * red);
            particle->start = from;
            particle->end = extent + from;
            particle->parameters = parameters;
        }
        count -= granted;
    }
}

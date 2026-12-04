/* USA LEVEL_01.REL:0x186E10.
 *
 * Initialize the timing fields of one particle. The pinned default is
 * eight bytes short, starting at +0x2C at Pokitaru. The qualified GNU EE
 * division-padding route reproduces the 256-byte body with the measured
 * allocator bindings and the named rand import at all twelve placements.
 * Integrate after reviewing the caller controls and return declarations.
 */
typedef struct {
    float active;
    float inverse_duration;
    float seed;
    int flags;
} ParticleTiming;

typedef struct {
    float duration;
    char pad04[0x28];
    float duration_scale;
} Config;

extern char *func_09FC18(int *count, char *emitter, int requested);
extern int rand(void);

char *func_186E10(char *emitter)
{
    Config *config = *(Config **)(emitter + 0x1C);
    int count;
    ParticleTiming *part = (ParticleTiming *)func_09FC18(&count, emitter, 1);
    float random;
    float quotient;
    float duration;

    if (count == 0)
        return 0;

    random = (float)rand();
    quotient = (float)(int)(random * 7.826379260222893e-06f);
    duration = config->duration + config->duration_scale * random;
    part->flags = 0;
    part->active = 1.0f;
    part->inverse_duration = 1.0f / duration;
    part->seed = __builtin_fabsf((random - quotient * 127773.0f) * 16807.0f -
                                quotient * 2836.0f) * 4.656612873077393e-10f;
    return (char *)part;
}

/* RAC5 role
 * Symbol: func_127008
 * Name: EmitRandomParticle
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits one particle for an emitter. It picks a random entry of
 *   the type list, takes one element from the matching stream and stores the
 *   emitter and the given height in it. The lifetime is random around the
 *   configured value, either continuous or in equal steps when at least two
 *   steps are configured; the spin is random within plus or minus the
 *   configured limit and eight bytes are random from 0 to 254. It returns 1
 *   when an element was granted and 0 otherwise.
 * Evidence: func_08E298 takes elements from a stream of the array at
 *   D_0016669C and rand supplies all random values. The use of the eight bytes
 *   and of the value at offset 4 is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x127008; 6 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x127008 */
typedef struct {
    float value_00;
    float life_04;
    char pad_08[5];
    unsigned char spread_0D;
    char pad_0E;
    unsigned char steps_0F;
    float spin_10;
} Settings;

typedef struct {
    char pad_00[0x10];
    unsigned char types_10[0x10];
    int count_20;
} TypeList;

typedef struct {
    char pad_00[0x54];
    Settings *settings_54;
    TypeList *types_58;
} Emitter;

typedef struct {
    Emitter *owner_00;
    float value_04;
    float life_08;
    float height_0C;
    float spin_10;
    unsigned char random_14[8];
} Particle;

typedef struct {
    char pad_00[0xCC];
} Stream;

extern Stream *D_0016669C;

extern int rand(void);
extern Particle *func_08E298(int *count, Stream *stream, int wanted);

static __inline__ int RandomInt(int n)
{
    if (n != 0) {
        return rand() % n;
    }
    return 0;
}

static __inline__ float RandomFloat(void)
{
    return (float)rand() * 4.656613e-10f;
}

static __inline__ float RandomRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * RandomFloat();
}

int func_127008(Emitter *o, float height)
{
    int count[1];
    Particle *p;
    Settings *s;
    TypeList *t;
    Stream *stream;
    int step;

    t = o->types_58;
    s = o->settings_54;
    count[0] = 1;
    stream = &D_0016669C[t->types_10[RandomInt(t->count_20)]];
    p = func_08E298(count, stream, 1);
    if (p != 0) {
        p->height_0C = height;
        p->owner_00 = o;
        if (s->steps_0F < 2) {
            p->life_08 = RandomRange(s->life_04 - (float)s->spread_0D, s->life_04 + (float)s->spread_0D);
        } else {
            step = RandomInt(s->steps_0F);
            p->life_08 = s->life_04 + ((float)step * (2.0f * (float)s->spread_0D / (float)s->steps_0F) - (float)s->spread_0D);
        }
        p->value_04 = s->value_00;
        p->spin_10 = RandomRange(-s->spin_10, s->spin_10);
        p->random_14[0] = rand() % 255;
        p->random_14[1] = rand() % 255;
        p->random_14[2] = rand() % 255;
        p->random_14[3] = rand() % 255;
        p->random_14[4] = rand() % 255;
        p->random_14[5] = rand() % 255;
        p->random_14[6] = rand() % 255;
        p->random_14[7] = rand() % 255;
        return 1;
    }
    return 0;
}

/* RAC5 role
 * Symbol: func_1B7600
 * Name: RiotCar_LevelSetup
 * Kind: descriptive
 * Subsystem: Riot car / Level setup
 * Confidence: high
 * Behavior: Prepares the shared data of the riot car class for a level. It
 *   calls func_1082A8, scales each of the five vectors at D_0021D810 to unit
 *   length unless its squared length is below 2^-22, and stores the two sounds
 *   found for the signatures 0xADF3F0ED and 0x430ECAF0 in D_0021D8A0 and
 *   D_0021D8A4.
 * Evidence: The class table names this slot RiotCar::level_setup.
 *   func_12D068 fixes up a GDE_Sound from a signature, and func_1082A8 returns
 *   a cached status word that is ignored here. What the five directions stand
 *   for is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1B7600; one complete USA placement
 */

/* LEVEL_07.REL:0x1B7600 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Sound Sound;

extern float sqrtf(float x);
extern Vec3 D_0021D810[5];
extern Sound *D_0021D8A0;
extern Sound *D_0021D8A4;

extern int func_1082A8(void);
extern Sound *func_12D068(unsigned int signature);

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *in, float k)
{
    out->x = in->x * k;
    out->y = in->y * k;
    out->z = in->z * k;
}

static __inline__ void Normalize(Vec3 *out, const Vec3 *in)
{
    float length2 = Dot(in, in);
    float scale;

    if (length2 < 2.384185791015625e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(length2);
    Scale(out, in, scale);
}

void func_1B7600(void)
{
    unsigned int i;

    func_1082A8();
    for (i = 0; i < 5; i++) {
        Normalize(&D_0021D810[i], &D_0021D810[i]);
    }
    D_0021D8A0 = func_12D068(0xADF3F0ED);
    D_0021D8A4 = func_12D068(0x430ECAF0);
}

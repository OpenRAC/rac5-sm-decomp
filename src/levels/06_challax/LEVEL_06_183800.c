/* RAC5 role
 * Symbol: func_183800
 * Name: ActivateMedicTurretShot
 * Kind: inferred
 * Subsystem: Weapons / Medic turret shot
 * Confidence: medium
 * Behavior: Activation method of a turret shot. It allocates four effect
 *   records, gives each its starting color and size, stores them in the shot's
 *   effect list and clears one field of the shot. It returns 1 when all four
 *   records are available and 0 as soon as one allocation fails.
 * Evidence: The class callback Lvl06MedicTurretShot::activate points here;
 *   func_08C818 returns a cleared effect record or 0, and the effect numbers
 *   come from the table D_00284B40. The drawing role of each record and the
 *   meaning of the cleared field are not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x183800; one complete USA placement
 */

/* LEVEL_06.REL:0x183800 */
struct Effect {
    int w0;
    char pad4[4];
    unsigned int w8;
    char padC[0xC];
    float f18;
    unsigned int w1C;
    char pad20[0xC];
    float f2C;
};

struct ShotEffects {
    struct Effect *s0;
    struct Effect *s1;
    struct Effect *s2;
    struct Effect *s3;
};

struct Shot {
    char pad0[0x58];
    struct ShotEffects *rec;
    char pad5C[0x14];
    int w70;
};

struct EffectIds {
    char pad0[0x1C];
    unsigned short h1C;
    char pad1E[0x16];
    unsigned short h34;
    char pad36[0x5E];
    unsigned short h94;
};

extern struct EffectIds D_00284B40;

extern struct Effect *func_08C818(int a, int b, unsigned int c, int d, int e);
extern struct Effect *func_08C5D8(int a, int b, int c, int d, int e);

int func_183800(struct Shot *o)
{
    struct ShotEffects *r;
    struct Effect *core;
    struct Effect *glow;
    struct Effect *trail;
    struct Effect *halo;

    r = o->rec;
    core = func_08C818(0, 1, D_00284B40.h34, 1, 1);
    if (core == 0) {
        return 0;
    }
    core->w8 = 0xFFFFFFFF;
    core->w1C = 0xFFFFFFFF;
    core->w0 = 0;
    core->f18 = 0.05000000074505806f;
    core->f2C = 0.02500000037252903f;
    r->s0 = core;
    glow = func_08C818(0, 1, D_00284B40.h34, 1, 1);
    if (glow == 0) {
        return 0;
    }
    glow->w8 = 0xFFFFFF00;
    glow->w1C = 0xFFFFFF00;
    glow->f2C = 0.05000000074505806f;
    glow->w0 = 0;
    glow->f18 = 0.10000000149011612f;
    r->s1 = glow;
    trail = func_08C5D8(0, 1, D_00284B40.h94, 1, 0);
    if (trail == 0) {
        return 0;
    }
    trail->w8 = 0xFFFFFF00;
    trail->w0 = 0;
    trail->f18 = 0.0f;
    r->s3 = trail;
    halo = func_08C818(0, 1, D_00284B40.h1C, 1, 0);
    if (halo == 0) {
        return 0;
    }
    halo->w0 = 0;
    halo->w8 = 0x55FFFFFF;
    halo->w1C = 0x55FFFFFF;
    r->s2 = halo;
    o->w70 = 0;
    return 1;
}

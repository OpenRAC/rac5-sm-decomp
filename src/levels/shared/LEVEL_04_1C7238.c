/* RAC5 role
 * Symbol: func_1C7238
 * Name: ActivateSurvivalBotTeleport
 * Kind: descriptive
 * Subsystem: Level 04 / SurvivalBotTeleport
 * Confidence: medium
 * Behavior: Initialises the object's state record: kind 2, a back pointer,
 *   and cleared link and progress words. It sets two flag bits, computes two
 *   end points 0.6 units either side of the position along the first axis and
 *   lowers both by 0.1, and computes a point 0.9 units along the second axis.
 *   It stores a random phase from 0 to 4, clears six words and returns 1.
 * Evidence: The class callback table names this body
 *   SurvivalBotTeleport::activate; rand is the only call. The first two rows
 *   of the object's matrix supply the axes. The use of the phase and of the
 *   six cleared words is unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1C7238, LEVEL_08.REL + 0x1F03B8,
 *   LEVEL_24.REL + 0x195E60; 3 complete USA placements share this behavior
 */

/* LEVEL_04.REL:0x1C7238 */
extern int rand(void);

typedef struct Obj Obj;

typedef struct {
    int w_00;
    char pad_04[0xC - 4];
    unsigned char pad_0C;
    unsigned char pad_0D;
    unsigned char kind_0E;
    unsigned char pad_0F;
    Obj *owner_10;
    int link_14;
    float a_18[3];
    float b_24[3];
    float c_30[3];
    int w_3C;
    int phase_40;
    int w_44[6];
} State;

struct Obj {
    float ax_00[3];
    char pad_0C[4];
    float ay_10[3];
    char pad_1C[4];
    float az_20[3];
    char pad_2C[4];
    float pos_30[3];
    char pad_3C[0x58 - 0x3C];
    State *state_58;
    char pad_5C[8];
    unsigned int flags_64;
};

static __inline__ void Scale3(float *d, float *v, float k)
{
    d[0] = v[0] * k;
    d[1] = v[1] * k;
    d[2] = v[2] * k;
}

static __inline__ void Add3(float *d, float *a, float *b)
{
    d[0] = a[0] + b[0];
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
}

static __inline__ void Sub3(float *d, float *a, float *b)
{
    d[0] = a[0] - b[0];
    d[1] = a[1] - b[1];
    d[2] = a[2] - b[2];
}

static __inline__ int RandomBelow(int n)
{
    return rand() % n;
}

int func_1C7238(Obj *o)
{
    float v[3];
    State *s;
    unsigned int i;

    s = o->state_58;
    s->kind_0E = 2;
    s->owner_10 = o;
    s->link_14 = 0;
    s->w_00 = 0;
    o->flags_64 |= 0x30;
    Scale3(v, o->ax_00, 0.6f);
    Add3(s->a_18, o->pos_30, v);
    Sub3(s->b_24, o->pos_30, v);
    s->a_18[1] -= 0.1f;
    s->b_24[1] -= 0.1f;
    s->phase_40 = RandomBelow(5);
    s->w_3C = 0;
    Scale3(v, o->ay_10, 0.9f);
    Add3(s->c_30, o->pos_30, v);
    for (i = 0; i < 6; i++)
        s->w_44[i] = 0;
    return 1;
}

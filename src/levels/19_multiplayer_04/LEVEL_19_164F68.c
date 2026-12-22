/* RAC5 role
 * Symbol: func_164F68
 * Name: EmitThrusterParticles
 * Kind: inferred
 * Subsystem: Effects / Emission
 * Confidence: medium
 * Behavior: Advances the two emission counters of an object. The rate grows
 *   from 0 to 1 as the state value at offset 0x38 falls from 200 to 0; the
 *   counters grow by 2 and 5 times the rate. The whole part of a counter that
 *   reached 1 is taken off and used as a particle count: the first group
 *   starts at one offset in object space, the second at one of two offsets
 *   chosen at random, with the object matrix and a size from a table.
 * Evidence: func_104C00 transforms an offset by the object matrix,
 *   func_0E8B80 and func_0D1238 receive a particle definition, a record, the
 *   count and two zero floats. The class of the object and the meaning of the
 *   value 200 are not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x164F68; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x164F68 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x38];
    float distance_38;
    float next_3C;
    float next_40;
} State;

typedef struct {
    float m[16];
    char pad_40[0x58 - 0x40];
    State *state_58;
} Obj;

typedef struct {
    Vec3 pos;
    float speed;
    float size;
    float turn;
    float life;
    int unk_1C;
    void *color;
} Spark;

typedef struct {
    float *matrix;
    float size;
    float life;
    void *color;
} Flash;

extern float floorf(float x);
extern int rand(void);
extern void func_104C00(Vec3 *out, Obj *obj, Vec3 *offset);
extern void func_0E8B80(void *def, Spark *arg, int count, float a, float b);
extern void func_0D1238(void **def, Flash *arg, int count, float a, float b);

extern char D_001D6E48[];
extern Vec3 D_001D6E70;
extern Vec3 D_001D6E80[];
extern const float D_001D6E98[];
extern char D_002E5A10[];
extern void *D_002E5A50;
extern void *D_002E5A54;

static __inline__ void Copy16(float *d, float *s)
{
    d[8] = s[8];
    d[9] = s[9];
    d[10] = s[10];
    d[11] = s[11];
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[12] = s[12];
    d[13] = s[13];
    d[14] = s[14];
    d[15] = s[15];
}

static __inline__ int Random(int n)
{
    return rand() % n;
}

static __inline__ void StartSparks(Spark *p, int n, float a, float b)
{
    p->color = D_001D6E48;
    p->size = 0.3f;
    p->turn = -1.0f;
    p->unk_1C = 0;
    p->life = 1.0f;
    func_0E8B80(D_002E5A54, p, n, a, b);
}
static __inline__ void EmitSparks(Obj *obj, float count)
{
    Spark p;

    func_104C00(&p.pos, obj, &D_001D6E70);
    p.speed = 0.0f;
    StartSparks(&p, count, p.speed, p.speed);
}

static __inline__ void StartFlashes(Flash *f, int count, float a, float b)
{
    void *def[2];

    def[0] = D_002E5A50;
    def[1] = 0;
    func_0D1238(def, f, count, a, b);
}

void func_164F68(Obj *obj)
{
    State *s = obj->state_58;
    float rate;
    float count;

    if (s->distance_38 != 200.0f) {
        rate = 1.0f - s->distance_38 / 200.0f;
        s->next_40 += rate * 2.0f;
        s->next_3C += rate * 5.0f;
        if (s->next_40 >= 1.0f) {
            count = floorf(s->next_40);
            s->next_40 -= count;
            EmitSparks(obj, count);
        }
        if (s->next_3C >= 1.0f) {
            Flash f;
            float m[16];
            unsigned char side;

            count = floorf(s->next_3C);
            s->next_3C -= count;
            side = Random(2);
            Copy16(m, obj->m);
            f.size = D_001D6E98[side];
            func_104C00((Vec3 *)&m[12], obj, &D_001D6E80[side]);
            f.matrix = m;
            f.life = 0.5f;
            f.color = D_002E5A10;
            StartFlashes(&f, count, 0.0f, 0.0f);
        }
    }
}

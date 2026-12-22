/* RAC5 role
 * Symbol: func_1B2328
 * Name: ReactToShieldBubbleHit
 * Kind: descriptive
 * Subsystem: Moby / ShieldBubble
 * Confidence: medium
 * Behavior: Returns 0 without effect when the current model entry is not of
 *   type 0x10000006. For modes 0, 5 and 9 it writes the table value of the
 *   given kind into ten random slots of the entry's net and, when the stored
 *   colour is not zero, launches three batches of records from a stored point
 *   in random directions. For other modes it disturbs the net at the given
 *   position (or at the other object's position), stores the normalized
 *   direction to that position and sets two counters to 0 and 3. It always
 *   returns 0.
 * Evidence: func_1B34D8 writes one slot of the net, func_1B4400 fills a
 *   table from the stored record with a scaled alpha, and the two counters are
 *   the ones the update of the same object steps down. The meaning of the mode
 *   values and of the unread fifth parameter is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1B2328; one complete USA placement
 */

/* LEVEL_10.REL:0x1B2328 */
typedef struct {
    char pad_00[0x24];
    unsigned int n_24;
} Net;

typedef struct {
    int w_00;
    int type_04;
    char pad_08[0x14];
    Net *net_1C;
} Msg;

typedef struct {
    int w_00;
    Msg *msg_04;
    char pad_08[0x34 - 8];
} Ent;

typedef struct {
    int w_00;
    Ent *ents_04;
} Model;

typedef struct {
    int w_00;
    float v_04[3];
    float v_10[3];
    unsigned int c_1C;
} Spark;

typedef struct {
    char pad_000[0x7C4];
    Spark spark_7C4;
    int w_7E4;
    int w_7E8;
    char pad_7EC[0x7FC - 0x7EC];
    float v_7FC[3];
} State;

typedef struct {
    char pad_00[0x40];
    Model *model_40;
    unsigned char idx_44;
    char pad_45[0x58 - 0x45];
    State *state_58;
} Obj;

extern short D_002308A0[];
extern float D_00230918;
extern void *D_00211A74;
extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_1B34D8(Obj *o, Net *net, unsigned int slot, short value);
extern void func_11FBB0(float *v, float a, float b);
extern void func_1B4400(void *a0, Spark *src, float scale);
extern void func_1B21F8(Obj *o, float *pos, float f);
extern int func_1224C0(float *m, Obj *o);
extern void func_123D68(float *out, float *m, float *src);

static __inline__ void VCopy(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ float Normalize3(float *v)
{
    float len2;
    float r0;
    float inv;

    len2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (len2 < 2.384185791015625e-07f) {
        return 0.0f;
    }
    r0 = sqrtf(len2);
    inv = 1.0f / r0;
    v[0] *= inv;
    v[1] *= inv;
    v[2] *= inv;
    return r0;
}

static __inline__ void RandDir(float *v)
{
    float r;
    float hi;

    r = (float)rand();
    hi = (float)(int)(r * 7.826379260222893e-06f);
    func_11FBB0(v, r, fabsf((r - hi * 127773.0f) * 16807.0f - hi * 2836.0f));
}

int func_1B2328(Obj *o, int mode, int kind, float *pos, int unused, char *other)
{
    State *st;
    Net *net;
    unsigned int i;
    unsigned int j;
    float *p;
    float m[16];

    if (o->model_40->ents_04[o->idx_44].msg_04->type_04 != 0x10000006) {
        return 0;
    }
    st = o->state_58;
    switch (mode) {
    case 0:
    case 5:
    case 9:
        net = o->model_40->ents_04[o->idx_44].msg_04->net_1C;
        if (net != 0) {
            for (i = 0; i < 10; i++) {
                func_1B34D8(o, net, (unsigned int)(rand() >> 2) % net->n_24, D_002308A0[kind]);
            }
            if (st->spark_7C4.c_1C != 0) {
                VCopy(st->spark_7C4.v_10, st->v_7FC);
                for (j = 0; j < 3; j++) {
                    RandDir(st->spark_7C4.v_04);
                    func_1B4400(D_00211A74, &st->spark_7C4, D_00230918);
                }
            }
        }
        return 0;
    default:
        p = pos;
        if (p == 0) {
            p = (float *)(other + 0x30);
            if (other == 0) {
                p = 0;
            }
        }
        func_1B21F8(o, p, (float)D_002308A0[kind] / 30000.0f);
        func_1224C0(m, o);
        func_123D68(st->spark_7C4.v_04, m, p);
        Normalize3(st->spark_7C4.v_04);
        st->w_7E8 = 0;
        st->w_7E4 = 3;
        return 0;
    }
}

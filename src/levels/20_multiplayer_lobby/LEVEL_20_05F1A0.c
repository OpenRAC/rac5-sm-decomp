/* RAC5 role
 * Symbol: func_05F1A0
 * Name: UpdateObjectPools
 * Kind: descriptive
 * Subsystem: Objects / Update loop
 * Confidence: high
 * Behavior: Runs one update of the object pools of D_00116F80. It calls the
 *   optional pre-update callback of every pool and refreshes the pool counts,
 *   clears three counters, counts the live objects in D_0010686C and drops
 *   live flags without a class. Each object that passes its three checks is
 *   updated through its class; when its update returns 1 it stays alive and is
 *   marked when its largest squared axis length lies outside 0.8 to 1.2. All
 *   others are released: the class count, live flag and live count are
 *   lowered. Last it calls the optional post-update callback of every pool.
 * Evidence: The callbacks are at 0x58 and 0x5C of the pool class and the
 *   object update at 0x14 of the object class; func_015540 tests a bit per
 *   object index and func_05F0D0 checks the handle of the object. The meaning
 *   of D_001447C4, D_00144888 and D_00144A10 is not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x05F1A0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x05F1A0 */
typedef struct Actor Actor;
typedef struct Body Body;

typedef struct ActorCls {
    char pad_00[0x58];
    void (*pre_58)(Actor *a);
    void (*post_5C)(Actor *a);
} ActorCls;

struct Actor {
    char pad_00[0x10];
    ActorCls *cls_10;
    char pad_14[0x44 - 0x14];
};

typedef struct BodyCls {
    char pad_00[0x14];
    int (*step_14)(Body *b);
    char pad_18[0x28];
    unsigned short count_40;
} BodyCls;

struct Body {
    float v0_00[3];
    char pad_0C[4];
    float v1_10[3];
    char pad_1C[4];
    float v2_20[3];
    char pad_2C[0x40 - 0x2C];
    BodyCls *cls_40;
    char pad_44[0x5C - 0x44];
    int w_5C;
    char pad_60[4];
    int flags_64;
    char pad_68[0x7B - 0x68];
    unsigned char b_7B;
    char pad_7C[4];
};

typedef struct World {
    char pad_00[0x34];
    Actor *actors_34;
    int nactors_38;
    char pad_3C[8];
    Body *bodies_44;
    int nbodies_48;
} World;

extern World *D_00116F80;
extern int D_001447C4[1];
extern int D_00144888[1];
extern int D_00144A10[1];
extern int D_0010686C[1];

extern void func_05F138(Actor *a);
extern int func_015540(Body *b);
extern int func_05F0D0(Body *b);
extern int func_0E6140(int k);
extern void func_062758(Body *b);

static __inline__ float *MaxP(float *a, float *b)
{
    return (*a < *b) ? b : a;
}

void func_05F1A0(void)
{
    Actor *a;
    Actor *aend;
    Body *b;
    Body *bend;
    float sq[3];
    float m;

    a = D_00116F80->actors_34;
    aend = a + D_00116F80->nactors_38;
    while (a != aend) {
        if (a->cls_10->pre_58 != 0) {
            a->cls_10->pre_58(a);
        }
        func_05F138(a);
        a++;
    }
    D_001447C4[0] = 0;
    D_00144888[0] = 0;
    D_00144A10[0] = 0;
    D_0010686C[0] = 0;
    b = D_00116F80->bodies_44;
    bend = b + D_00116F80->nbodies_48;
    for (; b < bend; b++) {
        if (b->flags_64 & 1) {
            if (b->cls_40 != 0) {
                D_0010686C[0]++;
            } else {
                b->flags_64 &= ~1;
            }
        }
    }
    b = D_00116F80->bodies_44;
    bend = b + D_00116F80->nbodies_48;
    for (; b < bend; b++) {
        if (b->w_5C == 0) {
            continue;
        }
        if (b->cls_40 == 0) {
            continue;
        }
        if (func_015540(b) == 0 && func_05F0D0(b) != 0 && func_0E6140(b->b_7B) != 0) {
            func_062758(b);
            if (b->cls_40->step_14(b) == 1) {
                sq[0] = b->v1_10[0] * b->v1_10[0] + b->v1_10[1] * b->v1_10[1] + b->v1_10[2] * b->v1_10[2];
                sq[1] = b->v2_20[0] * b->v2_20[0] + b->v2_20[1] * b->v2_20[1] + b->v2_20[2] * b->v2_20[2];
                sq[2] = b->v0_00[0] * b->v0_00[0] + b->v0_00[1] * b->v0_00[1] + b->v0_00[2] * b->v0_00[2];
                m = *MaxP(&sq[2], MaxP(&sq[1], &sq[0]));
                if (1.2f < m || m < 0.8f) {
                    b->flags_64 |= 0x800000;
                }
                continue;
            }
        }
        if (b->flags_64 & 1) {
            if (b->cls_40 != 0) {
                b->cls_40->count_40 = b->cls_40->count_40 - 1;
            }
        }
        b->flags_64 &= ~1;
        D_0010686C[0]--;
    }
    a = D_00116F80->actors_34;
    aend = a + D_00116F80->nactors_38;
    while (a != aend) {
        if (a->cls_10->post_5C != 0) {
            a->cls_10->post_5C(a);
        }
        a++;
    }
}

/* RAC5 role
 * Symbol: func_164750
 * Name: UpdateBuryBlossomShot
 * Kind: descriptive
 * Subsystem: Weapons / BuryBlossom
 * Confidence: high
 * Behavior: Update callback of the projectile fired by the Bury Blossom. In
 *   state 0 it applies gravity to the velocity, moves the projectile and tests
 *   a sphere of radius 0.5 against the world; on a hit it calls the damage
 *   callback of every object within 1.5, plays sounds, spawns the impact
 *   effects and either enters state 1 with a 30 tick timer or, when a callback
 *   answers 4, releases the projectile. In state 1 it counts the timer down
 *   and then releases the projectile.
 * Evidence: The function is the update slot of the BuryBlossomShot class.
 *   func_020278 is the sphere test, func_01CD48 collects the nearby objects,
 *   func_082F58 tears an object down and D_0022EDA0 supplies the damage for
 *   the current level and slot. The purpose of the flags set and cleared by
 *   func_1636E0 on the linked object is not known.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x165AA0
 */

/* LEVEL_02.REL:0x165AA0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int rand(void);

typedef struct Obj Obj;

typedef struct Model {
    char pad_00[0x20];
    int (*hit_20)(Obj *t, int a, int b, float *pos, float *dir, Obj *src, float k);
} Model;

typedef struct Link {
    char pad_00[0x64];
    unsigned int flags_64;
} Link;

typedef struct Mot {
    float v_00[3];
    Link *link_0C;
    void *sound_10;
} Mot;

struct Obj {
    char pad_00[0x30];
    float pos_30[3];
    char pad_3C[4];
    Model *model_40;
    char pad_44;
    unsigned char state_45;
    char pad_46[0x58 - 0x46];
    Mot *mot_58;
    char pad_5C[0x70 - 0x5C];
    float timer_70;
};

typedef struct Info {
    char pad_00[0x14];
    float f_14;
    float f_18;
    float f_1C;
    float f_20;
} Info;



extern int D_0022F770;
extern float D_0022EDA0[][4][4];
extern Info *D_0021C4CC;
extern Info *D_0021C4D0;
extern char D_00233B38[];
extern char D_0022CE08[];
extern char D_003AAF88[];

extern void func_1636E0(Link *l, int a, int b);
extern float func_020278(float *out, float *nrm, float *in, int k, int a, int b, float w);
extern unsigned int func_01CD48(Obj **out, int max, float *pos, int a, int b, int c, int d, float r);
extern int func_028A78(void);
extern void func_0872A0(Obj *o, Info *info, float a, float b, float c, float d,
                        void **handle, int loop, int g, int h, int priority, int j);
extern void func_0EDF88(float *pos, float *nrm, char *tbl);
extern void func_0E69C0(float *pos, char *a, char *b, float *k);
extern void func_082F58(Obj *o, int k);

static __inline__ float GetTuning(int column)
{
    return D_0022EDA0[D_0022F770 - 1][func_028A78()][column];
}

static __inline__ int RandMod(int n)
{
    return rand() % n;
}

static __inline__ void Add(float *v, const float *a)
{
    v[0] += a[0];
    v[1] += a[1];
    v[2] += a[2];
}

static __inline__ void SetSphere(float *s, const float *c, float r)
{
    s[3] = r;
    s[0] = c[0];
    s[1] = c[1];
    s[2] = c[2];
}

void func_164750(Obj *o)
{
    float in[4];
    float nrm[8];
    float hit[4];
    Obj *list[32];
    float rr;
    Mot *m;
    Obj *t;
    Model *md;
    unsigned int n, i;
    int ok;
    int st;
    int r;

    m = o->mot_58;
    if (m->link_0C != 0) {
        if (m->link_0C->flags_64 & 6) {
            m->link_0C = 0;
        }
    }
    st = o->state_45;
    if (st == 0) {
        m->v_00[1] = m->v_00[1] - (0.0027777780778706074f * STEP * STEP);
        Add(o->pos_30, m->v_00);
        SetSphere(in, o->pos_30, 0.5f);
        hit[3] = 1.0f;
        if (m->link_0C != 0) {
            func_1636E0(m->link_0C, -1, 8);
        }
        if (func_020278(hit, nrm, in, 0x28, 0, 0, in[3]) < in[3]) {
            n = func_01CD48(list, 0x20, hit, 0x129, 0x101, 0xFFFF, 1, 1.5f);
            ok = 1;
            for (i = 0; i < n; i++) {
                t = list[i];
                md = t->model_40;
                if (md->hit_20 != 0) {
                    r = md->hit_20(t, 0xD, 2, hit, 0, o, GetTuning(2));
                    if (r == 4) {
                        ok = 0;
                    }
                }
            }
            if (D_0021C4CC != 0) {
                func_0872A0(o, D_0021C4CC, D_0021C4CC->f_14, D_0021C4CC->f_18, D_0021C4CC->f_1C, D_0021C4CC->f_20, 0, 0, 0, 0, 0, 1);
            }
            if (ok != 0) {
                if (D_0021C4D0 != 0) {
                    func_0872A0(o, D_0021C4D0, D_0021C4D0->f_14, D_0021C4D0->f_18, D_0021C4D0->f_1C, D_0021C4D0->f_20, &m->sound_10, 0, 0, 0, 0, 1);
                }
                func_0EDF88(hit, nrm, D_00233B38);
                rr = (float)(RandMod(5) + 25);
                func_0E69C0(hit, D_0022CE08, D_003AAF88, &rr);
                o->state_45 = 1;
                o->timer_70 = 25.0f;
            } else {
                func_082F58(o, 1);
            }
        }
        if (m->link_0C != 0) {
            func_1636E0(m->link_0C, -9, 0);
        }
    } else if (st == 1) {
        o->timer_70 = o->timer_70 - 1.0f;
        if (o->timer_70 <= 0.0f) {
            func_082F58(o, 1);
        }
    }
}

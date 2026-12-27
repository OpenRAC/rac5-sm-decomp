/* RAC5 role
 * Symbol: func_136480
 * Name: UpdateBuryBlossomShot
 * Kind: descriptive
 * Subsystem: Weapons / BuryBlossom
 * Confidence: high
 * Behavior: Update callback of the projectile fired by the Bury Blossom in
 *   the multiplayer levels. In state 0 it applies gravity to the velocity,
 *   moves the projectile and tests a sphere of radius 0.5 against the world;
 *   on a hit it calls the damage callback of every object within 1.5, plays
 *   sounds, spawns the impact effects and either enters state 1 with a 30 tick
 *   timer or, when a callback answers 4, releases the projectile. In state 1
 *   it counts the timer down and then releases the projectile.
 * Evidence: The function is the update slot of the BuryBlossomShot class.
 *   func_01D388 is the sphere test, func_01A3D8 collects the nearby objects,
 *   func_06FF78 tears an object down and the damage is the third value of the
 *   row of D_001C2160 selected by D_001C3920 minus 16. The purpose of the
 *   flags set and cleared by func_1252D0 on the linked object is not known.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x137718
 */

/* LEVEL_17.REL:0x137718 */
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



extern int D_001C3920;
extern float D_001C2160[][8];
extern Info *D_001B0CFC;
extern Info *D_001B0D00;
extern char D_001C4FB8[];
extern char D_001C01C8[];
extern char D_002D3F30[];

extern void func_1252D0(void);
extern float func_01D388(float *out, float *nrm, float *in, int k, int a, int b, float w);
extern unsigned int func_01A3D8(Obj **out, int max, float *pos, int a, int b, int c, int d, float r);
extern void func_073C48(Obj *o, Info *info, float a, float b, float c, float d,
                        void **handle, int loop, int g, int h, int priority, int j);
extern void func_0D5850(float *pos, float *nrm, char *tbl);
extern void func_0CE948(float *pos, char *a, char *b, float *k);
extern void func_06FF78(Obj *o, int k);

static __inline__ float GetTuning(int column)
{
    return D_001C2160[D_001C3920 - 16][column];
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

void func_136480(Obj *o)
{
    float in[4];
    float nrm[8];
    float hit[4];
    Obj *list[32];
    float rr;
    Mot *m;
    int st;
    Obj *t;
    Model *md;
    unsigned int n, i;
    int ok;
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
            ((void (*)(Link *l, int a, int b))func_1252D0)(m->link_0C, -1, 8);
        }
        if (func_01D388(hit, nrm, in, 0x28, 0, 0, in[3]) < in[3]) {
            n = func_01A3D8(list, 0x20, hit, 0x129, 0x101, 0xFFFF, 1, 1.5f);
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
            if (D_001B0CFC != 0) {
                func_073C48(o, D_001B0CFC, D_001B0CFC->f_14, D_001B0CFC->f_18, D_001B0CFC->f_1C, D_001B0CFC->f_20, 0, 0, 0, 0, 0, 1);
            }
            if (ok != 0) {
                if (D_001B0D00 != 0) {
                    func_073C48(o, D_001B0D00, D_001B0D00->f_14, D_001B0D00->f_18, D_001B0D00->f_1C, D_001B0D00->f_20, &m->sound_10, 0, 0, 0, 0, 1);
                }
                func_0D5850(hit, nrm, D_001C4FB8);
                rr = (float)(RandMod(5) + 25);
                func_0CE948(hit, D_001C01C8, D_002D3F30, &rr);
                o->state_45 = 1;
                o->timer_70 = 25.0f;
            } else {
                func_06FF78(o, 1);
            }
        }
        if (m->link_0C != 0) {
            ((void (*)(Link *l, int a, int b))func_1252D0)(m->link_0C, -9, 0);
        }
    } else if (st == 1) {
        o->timer_70 = o->timer_70 - 1.0f;
        if (o->timer_70 <= 0.0f) {
            func_06FF78(o, 1);
        }
    }
}

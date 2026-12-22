/* RAC5 role
 * Symbol: func_1536B8
 * Name: UpdateGeyser
 * Kind: descriptive
 * Subsystem: Objects / Geyser
 * Confidence: high
 * Behavior: Updates a geyser. State 0 waits until a player is within 8 units
 *   and then enters state 1; after 0.8 seconds state 2 begins and the eruption
 *   sound starts. In state 2 the phase rises from 0 to 1 over 2.4 seconds, its
 *   sine is stored as the height, and until something was hit it tests both
 *   players against a column 4 units times that height; a player inside takes
 *   25 damage through the hit method of its object, and func_0648C0 is called
 *   when func_064860 allows it. After 2.4 seconds everything is reset and the
 *   sound stops. It returns nothing.
 * Evidence: It is the update callback of the original class Geyser.
 *   func_111648 returns the nearest player and the squared distance,
 *   func_111AA0 a player by number, func_0FCA30 tests two points with radii
 *   and a height, and SND_StopPositionalSound is an import. func_0648C0
 *   belongs to controller vibration or a similar player effect; this was not
 *   verified.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x1536B8; one complete USA placement
 */

/* LEVEL_18.REL:0x1536B8 */
typedef struct Obj Obj;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x20];
    int (*hit_20)(Obj *o, int a, int kind, Vec3 *pos, int b, Obj *source, float damage);
} ObjClass;

typedef struct {
    char pad_00[0xC];
    float phase_0C;
    float height_10;
    void *voice_14;
    unsigned char hit_18;
} Geyser;

struct Obj {
    char pad_00[0x30];
    Vec3 pos_30;
    char pad_3C[4];
    ObjClass *class_40;
    unsigned char variant_44;
    unsigned char state_45;
    char pad_46[0x12];
    Geyser *geyser_58;
    char pad_5C[0x14];
    float timer_70;
};

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
    char pad_3C[0xB8];
    int alive_F4;
    char pad_F8[0x4A4];
    Obj *object_59C;
} Player;

typedef struct {
    char pad_00[0x14];
    float f_14;
    float f_18;
    float f_1C;
    float f_20;
} Sound;

extern Sound *D_001BF0AC;

extern float sinf(float x);
extern void SND_StopPositionalSound__FP14SND_Positionalb(void *voice, int now);
extern int func_036BE8(Player *p);
extern long func_064860(Obj *o);
extern void func_0648C0(Obj *o, float x, float y, int a, int b, int c);
extern void func_072BC8(Obj *o, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char prio, int b0, float f0, float f1, float f2, float f3);
extern int func_0FCA30(Vec3 *a, float ra, Vec3 *b, float rb, float height);
extern Player *func_111648(Vec3 *pos, float *distance);
extern Player *func_111AA0(unsigned int index);

static __inline__ void CopyVec(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

void func_1536B8(Obj *o, float dt)
{
    Geyser *g = o->geyser_58;

    o->timer_70 += dt;
    if (o->state_45 == 0) {
        float distance;

        if (func_111648(&o->pos_30, &distance) && distance < 64.0f) {
            o->timer_70 = 0.0f;
            o->state_45 = 1;
        }
    } else if (o->state_45 == 1) {
        if (o->timer_70 > 0.8f) {
            g->phase_0C = 0.0f;
            o->state_45 = 2;
            o->timer_70 = 0.0f;
            if (D_001BF0AC != 0) {
                func_072BC8(o, D_001BF0AC, &g->voice_14, 0, 0, 0, 0, 1, D_001BF0AC->f_14, D_001BF0AC->f_18, D_001BF0AC->f_1C, D_001BF0AC->f_20);
            }
        }
    } else if (o->state_45 == 2) {
        float height;

        g->phase_0C += dt / 2.4f;
        g->height_10 = sinf(g->phase_0C * 3.1415927f);
        height = g->height_10 * 4.0f;
        if (!g->hit_18) {
            unsigned int i;

            for (i = 0; i < 2; i++) {
                Player *p = func_111AA0(i);

                if (p != 0 && p->alive_F4 != 0 && !func_036BE8(p)) {
                    Vec3 to;
                    Vec3 from;

                    CopyVec(&to, &p->pos_30);
                    to.y += 0.6f;
                    CopyVec(&from, &o->pos_30);
                    from.y += 0.4f;
                    if (func_0FCA30(&to, 0.4f, &from, 0.45f, height)) {
                        Obj *target = p->object_59C;

                        target->class_40->hit_20(target, 0, 2, &o->pos_30, 0, o, 25.0f);
                        g->hit_18 = 1;
                        if (func_064860(target)) {
                            func_0648C0(target, 0.0f, 0.0f, 0, 0, 0);
                        }
                    }
                }
            }
        }
        if (o->timer_70 > 2.4f) {
            g->phase_0C = 0.0f;
            o->state_45 = 0;
            o->timer_70 = 0.0f;
            g->hit_18 = 0;
            if (g->voice_14 != 0) {
                SND_StopPositionalSound__FP14SND_Positionalb(g->voice_14, 1);
                g->voice_14 = 0;
            }
        }
    }
}

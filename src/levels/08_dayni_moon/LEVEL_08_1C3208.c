/* RAC5 role
 * Symbol: func_1C3208
 * Name: MonsterRamSpawnerUpdate
 * Kind: descriptive
 * Subsystem: Spawners / Monster ram
 * Confidence: high
 * Behavior: Per-frame update of a monster spawner. While closed it switches
 *   the door light on or off with the hero in the near volume and opens when
 *   the hero enters the trigger volume. While open it drops dead spawns from
 *   its list of six and, when the timer runs out, spawns one enemy at a random
 *   entry with a sound and an effect burst. It stops when the door reaches
 *   state 3 and starts again when the hero enters the exit volume with the
 *   door in state 1.
 * Evidence: The class callback table names this slot
 *   MonsterRamSpawner::update. func_08C780 tests a point against a volume,
 *   func_1C0A58 creates the enemy, func_178460 and func_178498 switch the door
 *   light, and D_00271928 holds the spawn delays per kind. The hero position
 *   is read at 0x30 of D_002843D0.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1C3208; one complete USA placement
 */

/* LEVEL_08.REL:0x1C3208 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Obj Obj;

struct Obj {
    char pad_00[0x30];
    Vec4 pos_30;
    char pad_40[5];
    unsigned char state_45;
    unsigned char kind_46;
    char pad_47[0xD];
    struct Src1C0A58 *info_54;
    struct Ext *ext_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[8];
    float timer_70;
};

struct Src1C0A58 {
    int ids_00[7];
    void *trig_1C;
    Obj *door_20;
    void *exit_24;
    char pad_28[4];
    void *near_2C;
};

struct Ext {
    Obj *spawns_00[6];
    unsigned int count_18;
    int npts_1C;
    char pad_20[4];
    char fx_24[0x30];
    unsigned char lit_54;
};

typedef struct {
    float m_00[9];
    float pos_24[3];
    float a_30;
    float b_34;
    float c_38;
    void *tex_3C;
} Burst;

struct GDE_Sound;
struct VEC3;
struct SND_Positional;

extern char D_002843D0[];
extern float D_00271928[];
extern struct GDE_Sound *D_00251EA4;
extern unsigned int D_0023CB38;
extern char D_003E8940[];

extern int func_08C780(void *a, float *p);
extern void func_178460(char *record, unsigned char value);
extern void func_178498(Obj *a0);
extern Obj *func_1C0A58(struct Src1C0A58 *src, int param);
extern int SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(struct GDE_Sound *s, const struct VEC3 *p, float f, struct SND_Positional **out, unsigned int v);
extern void func_134E20(void *dst, void *src);
extern void func_22D3C8(void *fx, Burst *b, int n, float x, float y);
extern int rand(void);

static __inline__ float *HeroPos(void)
{
    char *g;

    g = D_002843D0;
    return (float *)(g + 0x30);
}

void func_1C3208(Obj *o)
{
    struct Src1C0A58 *in;
    struct Ext *e;
    Obj *door;
    Obj *s;
    Vec4 *pos;
    Burst b;
    float *hero;
    unsigned int i;
    int k;
    int n;

    in = o->info_54;
    e = o->ext_58;
    switch (o->state_45) {
    case 0:
        hero = HeroPos();
        door = in->door_20;
        if (func_08C780(in->near_2C, hero)) {
            if (e->lit_54 == 0) {
                func_178460((char *)door, 1);
                e->lit_54 = 1;
            }
        } else {
            if (e->lit_54 != 0) {
                func_178498(door);
                e->lit_54 = 0;
            }
        }
        if (func_08C780(in->trig_1C, hero)) {
            func_178498(door);
            o->state_45 = 1;
            e->lit_54 = 0;
        }
        break;
    case 1:
    case 3:
        if (in->door_20->state_45 == 3) {
            o->state_45 = 2;
            break;
        }
        for (i = 0; i < e->count_18; i++) {
            if (e->spawns_00[i]->flags_64 & 6) {
                e->count_18--;
                e->spawns_00[i] = e->spawns_00[e->count_18];
                i--;
            }
        }
        if (e->count_18 >= 6) {
            break;
        }
        o->timer_70 = o->timer_70 - 1.0f;
        if (!(o->timer_70 < 0.0f)) {
            break;
        }
        o->timer_70 = D_00271928[o->kind_46];
        n = e->npts_1C;
        if (n != 0) {
            k = rand() % n;
        } else {
            k = 0;
        }
        s = func_1C0A58(in, in->ids_00[k]);
        if (s == 0) {
            break;
        }
        pos = &s->pos_30;
        SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(D_00251EA4, (const struct VEC3 *)pos, 0.0f, 0, D_0023CB38);
        func_134E20(&b, s);
        b.pos_24[0] = pos->x;
        b.pos_24[1] = pos->y;
        b.pos_24[2] = pos->z;
        b.pos_24[1] = b.pos_24[1] + 1.0f;
        b.a_30 = 0.8660253882408142f;
        b.b_34 = 0.5f;
        b.c_38 = 1.0f;
        b.tex_3C = D_003E8940;
        func_22D3C8(e->fx_24, &b, 100, 0.0f, 0.0f);
        e->spawns_00[e->count_18] = s;
        e->count_18++;
        break;
    case 2:
        if (in->door_20->state_45 == 1) {
            if (func_08C780(in->exit_24, HeroPos())) {
                o->state_45 = 3;
            }
        }
        break;
    }
}

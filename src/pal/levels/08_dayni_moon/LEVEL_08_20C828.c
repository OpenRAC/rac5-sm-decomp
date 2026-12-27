/* RAC5 role
 * Symbol: func_20C828
 * Name: UpdateRamTorsoDrive
 * Kind: descriptive
 * Subsystem: Actors / ClankRamTorso
 * Confidence: high
 * Behavior: Alternates the active and recovery intervals of a ram attack. Activation
 *   reduces the motion value by at least 0.48 and can play a sound. Selects drive
 *   settings from the attack flag and speed threshold.
 * Evidence: ClankRamTorso_Update and UpdateEnemyRamTorso both call this routine.
 *   DriveActor receives full throttle during the active interval.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x20DD78
 */
typedef struct Ent2C { float thr; char pad4[0x28]; } Ent2C;
typedef struct Cfg {
    Ent2C *ents;
    int f4;
    unsigned short h8;
    unsigned short hA;
} Cfg;
typedef struct St {
    float x;
    char pad4[0x58];
    unsigned short h5C_unused;
} St;
typedef struct StB {
    float x;
    char pad4[0x54];
    char at58[0x30];
    unsigned short cnt;
    unsigned char flag;
} StB;
typedef struct Obj { char pad0[0x58]; StB *st; } Obj;
typedef struct Aux { char pad0[0x14]; float f14, f18, f1C, f20; } Aux;

extern Aux *D_003EB3D8;
extern void func_2200D8(void *p);
extern void func_088940(Obj *o, Aux *a, int b, int c, int d, int e, int f, int g,
                        float f0, float f1, float f2, float f3);
extern void func_034FD0(StB *s, Obj *o, Ent2C *e, float a, float b);
extern void func_035958(StB *s, Obj *o, void *p, Ent2C *e, int f4);

void func_20C828(Obj *o, int doit, Cfg *cfg, float a, float b)
{
    StB *s;
    float x;
    Ent2C *e;

    s = o->st;
    func_2200D8(&s->at58[4]);
    if (s->cnt != 0) {
        s->cnt--;
    } else if (s->flag != 0) {
        s->flag = 0;
        s->cnt = cfg->hA;
    } else if (doit != 0) {
        if (D_003EB3D8 != 0) {
            func_088940(o, D_003EB3D8, 0, 0, 0, 0, 0, 1,
                        D_003EB3D8->f14, D_003EB3D8->f18, D_003EB3D8->f1C, D_003EB3D8->f20);
        }
        s->flag = 1;
        x = s->x;
        s->cnt = cfg->h8;
        if (x <= 0.0f) {
            s->x = x + -0.48f;
        } else {
            s->x = x + (x / cfg->ents->thr * -(0.19999998807907104f * 30.0f / 25.0f) + -0.48f);
        }
    }
    if (s->flag != 0) {
        func_034FD0(s, o, cfg->ents + 1, a, 1.0f);
    } else if (cfg->ents->thr < s->x) {
        func_034FD0(s, o, cfg->ents + 1, a, 0.0f);
    } else {
        func_034FD0(s, o, cfg->ents, a, b);
    }
    func_035958(s, o, (char *)s + 0x8B, cfg->ents + s->flag, cfg->f4);
}

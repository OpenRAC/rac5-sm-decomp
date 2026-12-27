/* RAC5 role
 * Symbol: func_19A7B0
 * Name: UpdateTreehouseTurretPickup
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Rotates the pickup and grants weapon 14 within one unit of the player. Shows
 *   its name in message 0x1669 for 75 frames when available and hides the pickup until
 *   the timer exceeds 750.
 * Evidence: TreehouseTurretPickup.update queues func_19A760 to draw the effect. Flag 0x20
 *   blocks the proximity check during the roughly 30-second cooldown.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x19BBC8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct V {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Obj {
    char pad_00[0x30];
    Vec3 pos_30;
    char pad_3C[0x1C];
    void *link_58;
    char pad_5C[8];
    int flags_64;
    char pad_68[8];
    float t_70;
} Obj;

typedef struct {
    char pad_00[0x10];
    int text_10;
} Prompt;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
} Player;

extern Player D_00201040;
extern char D_001D75A0[];
extern char D_00362568[];

extern int sprintf(char *buf, const char *fmt, ...);
extern void func_0FC988(void *a, char *b, int c);
typedef struct DrawContext DrawContext;

extern void func_19A760(DrawContext *context, Obj *object);
extern void func_092430(int callback_word, int object_word, int flags, int index);
extern void func_119FD0(float *v, float f);
extern void func_11AD78(Obj *a, Obj *b, float *v);
extern int func_022400(int a, int b);
extern Prompt *func_022448(int a, int b);
extern void func_021908(Player *p, int a);
extern char *func_127FB0(int a);
extern void func_0B2778(void);
extern void func_0B28E8(char *s, int a, int b);
extern void func_022E18(int a, int b);

static __inline__ float Dist2(Vec3 *a, Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

void func_19A7B0(Obj *o)
{
    float v[12];
    Prompt *p;
    Player *pl;
    void *link;

    link = o->link_58;
    if ((o->flags_64 & 0x20) == 0) {
        func_0FC988(link, D_001D75A0, 2);
        /* The draw queue stores both pointers as 32-bit words. */
        func_092430((int)func_19A760, (int)o, 0, 0);
    } else {
        o->t_70 = o->t_70 + 1.0f;
        if (!(750.0f < o->t_70)) {
            return;
        }
        o->t_70 = 0.0f;
        o->flags_64 = o->flags_64 & ~0x20;
    }
    func_119FD0(v, (0.10471976548433304f * STEP));
    func_11AD78(o, o, v);
    pl = &D_00201040;
    if (Dist2(&o->pos_30, &pl->pos_30) < 1.0f) {
        func_022400(0xE, -1);
        p = func_022448(0xE, -1);
        if (p != 0) {
            func_021908(pl, 0xE);
            sprintf(D_00362568, func_127FB0(0x1669), func_127FB0(p->text_10));
            func_0B2778();
            func_0B28E8(D_00362568, 0, 0x4B);
            func_022E18(0xE, -1);
        }
        o->flags_64 = o->flags_64 | 0x20;
    }
}

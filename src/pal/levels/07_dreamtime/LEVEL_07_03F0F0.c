/* RAC5 role
 * Symbol: func_03F0F0
 * Name: UpdatePlayerFrame
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: high
 * Behavior: Process player actions, movement, animations and attachments. Follow the
 *   player with the linked part and count frames in the current state. Clamp the effect
 *   strength to zero through one and set its next change to about -0.048.
 * Evidence: EnterPlayerState runs before UpdatePlayerTilt and the idle update. The two
 *   effect channels still receive 1/60 s and the state counter resets on a change.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x03F220
 */
struct Obj;
typedef struct Obj Obj;
typedef struct Object Object;
typedef struct Actor Actor;

typedef struct V4 {
    float x, y, z, w;
} V4;

typedef struct Part {
    char pad0[0x30];
    V4 pos;
} Part;

typedef struct Hi {
    unsigned char b0 : 1;
    unsigned int rest : 31;
} Hi;

typedef union Flags {
    unsigned long long all;
    struct {
        unsigned int lo;
        Hi hi;
    } w;
} Flags;

typedef union Flags2 {
    unsigned long long all;
    struct {
        unsigned int lo;
        float f96C;
    } w;
} Flags2;

typedef struct Player {
    char pad0[0x30];
    V4 pos;
    char pad40[0x100 - 0x40];
    short state;
    short next;
    short prev;
    char pad106[0x2C0 - 0x106];
    float t2C0;
    char pad2C4[0x59C - 0x2C4];
    Part *link;
    char pad5A0[0x960 - 0x5A0];
    Flags flags;
    Flags2 flags2;
    char pad970[0x984 - 0x970];
    unsigned int cnt984;
    char pad988[0x994 - 0x988];
    float f994;
    char pad998[0xAA0 - 0x998];
    float tAA0;
    char padAA4[0xFC0 - 0xAA4];
    float fFC0;
    float fFC4;
    char padFC8[0xFCC - 0xFC8];
    unsigned char bFCC;
} Player;

typedef struct World {
    char pad0[0x24];
    int w24;
} World;

extern World *D_002082AC[1];

extern void func_03C3B0(void *obj);
extern void func_03E460(Player *p);
extern void func_04BB70(Player *p);
extern void func_064658(char *record);
extern int func_051F88(Object *object);
extern void func_04FC00(Player *p);
extern int func_05E5E0(Player *p);
extern int func_0573B0(Player *p);
extern void func_05CC38(Player *p);
extern void func_03F4B0(Player *p);
extern void func_03F768(Player *p);
extern void func_03E890(Player *p);
extern void func_03C928(Player *p);
extern void func_03CB90(Player *p);
extern void func_03EE00(struct Obj *o, float d);
extern void func_03EEF8(Actor *a);
extern void func_04D308(Player *p);
extern void func_04D968(Player *p);
extern int func_03C910(char *object);
extern void func_003B70(int a0);
extern void func_003BF0(void);
extern int func_0297A8(int a0, int a1);
extern long long func_029800(int a0);
extern void func_129220(float *dst, float *src);
extern void func_029888(int a, int b, float f, float *c);
extern void func_029680(Obj *o, float *acc, float dt);
extern void func_06BCF0(Player *p, int a1);

static __inline__ void V4Copy(V4 *d, V4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ float Clamp(float v, float lo, float hi)
{
    float *r;
    float *rv = &v;
    float *rl = &lo;
    float *rh = &hi;

    if (v < lo)
        r = rl;
    else if (hi < v)
        r = rh;
    else
        r = rv;
    return *r;
}

void func_03F0F0(Player *p, float dt)
{
    float buf[12];
    int r1;
    int r2;

    func_03C3B0(p);
    func_03E460(p);
    func_04BB70(p);
    func_064658((char *)p);
    func_051F88((Object *)p);
    func_04FC00(p);
    func_05E5E0(p);
    func_0573B0(p);
    func_05CC38(p);
    func_03F4B0(p);
    func_03F768(p);
    if (p->state != 0xD && p->state != 0x25)
        func_03E890(p);
    func_03C928(p);
    func_03CB90(p);
    func_03EE00((struct Obj *)p, dt);
    func_03EEF8((Actor *)p);
    func_04D308(p);
    func_04D968(p);
    p->t2C0 += 1.0f;
    if (p->cnt984 != 0) {
        p->cnt984 -= 1;
        if ((float)p->cnt984 < 0.0f)
            p->cnt984 = 0;
    }
    if (func_03C910((char *)p) == 0) {
        if (p->flags2.w.f96C <= 0.0f && p->state != 0x37)
            p->next = 0x2A;
    }
    if (p->state != 0xD) {
        if (p->link != 0) {
            V4Copy(&p->link->pos, &p->pos);
            p->link->pos.y += p->f994;
        }
        if (p->state != 0xD && p->state != 0x1F) {
            if (D_002082AC[0]->w24 == 2)
                func_003B70(0);
        }
    }
    if ((p->flags.all & 0x0080010000000000ULL) != 0)
        p->flags.all &= ~0x100000000ULL;
    if ((p->flags2.all & 0x40) == 0)
        func_003BF0();
    r2 = (int)p + 0x5EC;
    r1 = (int)p + 0x7A8;
    func_0297A8(r2, p->flags.w.hi.b0);
    func_0297A8(r1, p->flags.w.hi.b0);
    if (func_029800(r2) != 0 || func_029800(r1) != 0) {
        func_129220(buf, (float *)p);
        func_029888(r2, p->flags.w.hi.b0, 0.016666668f, buf);
        func_029888(r1, p->flags.w.hi.b0, 0.016666668f, buf);
        if (p->bFCC != 0)
            func_029680((Obj *)r2, &p->f994, 0.016666668f);
    }
    func_06BCF0(p, 0);
    p->fFC0 = Clamp(p->fFC0 + p->fFC4, 0.0f, 1.0f);
    p->fFC4 = -0.047999047f;
    if (p->state != p->prev) {
        p->prev = p->state;
        p->tAA0 = 0.0f;
    } else {
        p->tAA0 += 1.0f;
    }
}

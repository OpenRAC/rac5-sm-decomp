/* RAC5 role
 * Symbol: func_16E170
 * Name: UpgradeEligibleWeapon
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Raises the selected weapon by one level up to level two, searching slots 2
 *   through 14 for a substitute if needed. Starts a removal delay of about 30 frames.
 * Evidence: func_021670 filters the fallback slots. Reaching level two with weapon 2
 *   equipped can also spawn an object linked to its owner.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x16F4C8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Entry {
    char pad[0x24];
    int hash;
    char pad28[0x1C];
};
struct Table {
    char pad[0x34];
    struct Entry *entries;
    unsigned count;
};
struct Spawn {
    char pad[0x58];
    int *link;
    char pad5C[8];
    unsigned flags;
    char pad68[0xC];
    char sub[1];
};
struct Owner {
    char pad_00[0xF4];
    int w_F4;
    int ctx;
    char pad_FC[0x4A0];
    int w_59C;
    char pad_5A0[4];
    int link_id;
    struct Spawn *spawn;
    char pad_5AC[0x3F4];
    unsigned int state;
};

typedef struct {
    char data[0x54];
} Cell;

typedef struct Slot {
    char pad_00[0x3C];
    unsigned int level;
} Slot;

typedef struct Tag {
    int id;
    unsigned int color;
    int pad[2];
} Tag;

typedef struct Cfg {
    char pad_00[0x14];
    float f14;
    float f18;
    float f1c;
    float f20;
} Cfg;

typedef struct Sub {
    char pad_00[4];
    float scale_src[1];
    char pad_08[0x54];
    float timer;
} Sub;

typedef struct Ent {
    char pad_00[0x45];
    unsigned char mode;
    char pad_46[0x12];
    Sub *sub;
} Ent;

extern Cfg *D_001BE1F4;

extern void func_18E008(Tag *t);
extern void func_0CD280(float scale, float *p, unsigned int color);
extern void func_073518(Ent *self, Cfg *cfg, float a, float b, float c, float d, int e, int f, int g, int h, int i, int j);
extern char *func_021620(char *item);
extern int func_021670(char *item, void *other);
extern Cell *func_0220C8(unsigned int row, int column);
extern struct Spawn *func_12D3E0(int unused, struct Owner *owner);
extern void func_12BBA8(char *object, int value);
extern void func_0153A8(char *o, int mode);

static __inline__ unsigned int *MinPtr(unsigned int *a, unsigned int *b)
{
    if (*a < *b)
        return a;
    return b;
}

void func_16E170(Ent *self, struct Owner *own)
{
    Tag tag;
    unsigned int lo;
    unsigned int hi;
    Sub *sub;
    Cfg *cfg;
    Slot *slot;
    struct Spawn *sp;
    unsigned int state;
    unsigned int prev;
    unsigned int level;
    unsigned int i;

    tag.id = own->w_59C;
    tag.color = 0xFF80FFFF;
    sub = self->sub;
    func_18E008(&tag);
    func_0CD280(1.5f, &sub->scale_src[0], 0x80FFFF);
    cfg = D_001BE1F4;
    if (cfg != 0)
        func_073518(self, cfg, cfg->f14, cfg->f18, cfg->f1c, cfg->f20, 0, 0, 0, 0, 0, 1);
    slot = (Slot *)func_021620((char *)own);
    state = own->state;
    if (state - 2 >= 14 || slot->level == 2) {
        state = 0;
        for (i = 2; i < 15; i++) {
            if (func_021670((char *)own, (void *)i) == 0)
                continue;
            if (((Slot *)func_0220C8(i, own->ctx))->level == 2)
                continue;
            slot = (Slot *)func_0220C8(i, own->ctx);
            state = i;
            break;
        }
    }
    if (state != 0) {
        prev = slot->level;
        lo = prev + 1;
        hi = 2;
        level = *MinPtr(&lo, &hi);
        slot->level = level;
        if (prev != level) {
            if (state == 2 && own->state == state && level == state) {
                sp = func_12D3E0(own->link_id, own);
                if (sp != 0) {
                    func_12BBA8((char *)own->link_id, (int)sp);
                    *sp->link = (int)own;
                }
            }
            func_0153A8((char *)own, state);
        }
    }
    self->mode = 5;
    sub->timer = (36.00071716308594f / STEP);
}

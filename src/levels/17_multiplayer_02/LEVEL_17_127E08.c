/* RAC5 role
 * Symbol: func_127E08
 * Name: AcidbombEpoxy_Update
 * Kind: descriptive
 * Subsystem: Multiplayer / Acid bomb
 * Confidence: high
 * Behavior: Per-frame update of the acid that sticks to a target. When the
 *   target or the second linked object is no longer active it shuts itself
 *   down. Otherwise it calls the damage callback of the target with a scaled
 *   damage from D_001C10A8, its own position and direction, and shuts itself
 *   down when the result is 3.
 * Evidence: The class table names this callback AcidbombEpoxy::update. An
 *   object is active when the low four bits of its flags are 1. The damage is
 *   multiplied by D_001D1930 while the mode of the damage record is 1 or 2.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x127E08; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x127E08 */
typedef struct Class {
    char pad_00[0x20];
    int (*fn)(float scale, void *target, int a, int b, void *c, void *d, void *e);
} Class;

typedef struct Target {
    char pad_00[0x40];
    Class *cls;
    char pad_44[0x64 - 0x44];
    unsigned int flags;
} Target;

typedef struct Data {
    char pad_00[4];
    Target *first;
    Target *second;
} Data;

typedef struct Sub {
    int mode;
    float scale;
    int b;
    int c;
} Sub;

typedef struct Cfg {
    char pad_00[0x130];
    Sub sub;
} Cfg;

extern Cfg D_001C10A8;
extern float D_001D1930;
extern void func_06FF78(char *obj, int a1);

static __inline__ int GetMode(Cfg *c)
{
    return c->sub.mode;
}

void func_127E08(char *obj)
{
    Data *d;
    Target *first;
    Target *t;
    Class *cls;
    void *pos;
    Cfg *c;
    Sub *s;
    float f;
    int r;

    d = *(Data **)(obj + 0x58);
    first = d->first;
    if (first == 0) {
        goto fail;
    }
    if ((first->flags & 0xF) != 1) {
        d->first = 0;
    }
    t = d->first;
    if (t == 0 || d->second == 0 || (d->second->flags & 0xF) != 1) {
fail:
        func_06FF78(obj, 1);
        return;
    }
    d = (Data *)((char *)d + 0xC);
    cls = t->cls;
    pos = obj + 0x30;
    if (cls->fn == 0) {
        r = -1;
    } else {
        c = &D_001C10A8;
        s = &c->sub;
        if (GetMode(c) != 0 && GetMode(c) >= 0 && GetMode(c) < 3) {
            f = D_001D1930 * s->scale;
        } else {
            f = s->scale;
        }
        r = cls->fn(f, t, s->b, s->c, pos, d, obj);
    }
    if (r == 3) {
        func_06FF78(obj, 1);
    }
}

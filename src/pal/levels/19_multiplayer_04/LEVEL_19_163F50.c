/* RAC5 role
 * Symbol: func_163F50
 * Name: UpdateTurretOccupancy
 * Kind: descriptive
 * Subsystem: Multiplayer / Player turret
 * Confidence: high
 * Behavior: Checks both players after a half-second delay and offers prompt 0x1683 to an
 *   eligible operator. While occupied, handles steering and updates the turret bounds.
 * Evidence: PlayerTurret_Update dispatches this step. Button 0x1000 enters the turret and
 *   a span over eight units on either horizontal axis selects the larger bounds pool.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x1652B8
 */
typedef struct Obj Obj;

typedef struct {
    char pad0[4];
    char *ents;
    char pad8[0x3F - 8];
    unsigned char b3F;
} Model;

typedef struct {
    char pad0[0xC];
    int w0C;
    int w10;
    int w14;
} Ent;

typedef struct {
    char pad0[0xC0];
    char sub[0x2C];
    int w2C;
} Tgt;

typedef struct {
    char pad0[0xF4];
    int wF4;
} Cand;

typedef struct {
    unsigned short h0;
    char pad2;
    unsigned char b3;
    Obj *target;
} Slot;

typedef struct {
    Tgt *w0;
    char pad4[4];
    float f8;
    char padC[0x30 - 0xC];
    unsigned short h30;
    char pad32;
    unsigned char b33;
    Obj *w34;
    char pad38[0x48 - 0x38];
    unsigned char b48;
} Rec;

typedef struct {
    char pad[0x68];
} Pool;

struct Obj {
    char pad0[0x40];
    Model *model;
    unsigned char b44;
    unsigned char b45;
    char pad46[0x58 - 0x46];
    Rec *rec;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float f70;
};

extern Pool D_001DE578[];

extern void *func_113490(int index);
extern int func_165740(Obj *a, Cand *b);
extern void func_037058(Cand *o);
extern char *func_10F9D0(int id);
extern void func_0A3B98(void *a, void *b, void *c, void *d, void *e);
extern unsigned int func_0799B0(int mode);
extern void func_164A08(Obj *o, Cand *t);
extern void func_164F68(Obj *o);
extern unsigned int func_079870(void);
extern void func_079810(unsigned int value);
extern int func_1656E0(Obj *e);
extern void func_1648E8(Obj *o);
extern void func_164360(Obj *o, char *sub, float dt);
extern int func_0749E8(float *lo, float *hi, Obj *t);
extern void func_0868F0(Pool *pool, unsigned int index);
extern void func_086308(Pool *pool, Slot *slot, float *lo, float *hi, unsigned int flags);
extern void func_1651D0(Obj *o);

void func_163F50(Obj *o, float dt)
{
    Rec *rec;
    Cand *c;
    Tgt *t;
    char *p;
    int oa;
    int oa2;
    Pool *old;
    float dx;
    float dz;
    Slot *s;
    Model *model;
    Ent *ent;
    unsigned int i;
    unsigned int f;
    unsigned int alt;
    unsigned int base;
    unsigned int fl;
    int big;
    float lo[4];
    float hi[4];

    rec = o->rec;
    if (o->b45 == 0) {
        if (0.5f <= rec->f8) {
            for (i = 0; i < 2; i++) {
                c = func_113490(i);
                if (c != 0 && func_165740(o, c) != 0) {
                    func_037058(c);
                    func_0A3B98((void *)(c->wF4 - 1), 0, func_10F9D0(0x1683), 0, 0);
                    if ((func_0799B0(2) & 0x1000) != 0) {
                        func_164A08(o, c);
                        break;
                    }
                }
            }
        }
        func_164F68(o);
    } else if (o->b45 == 1) {
        t = rec->w0;
        p = (char *)t + 0xC0;
        func_037058((Cand *)t);
        if (func_079870() != 0x200) {
            func_079810(0x10);
        }
        if (func_1656E0(o) != 0) {
            goto done;
        }
        func_1648E8(o);
        if (0.5f <= rec->f8 && *(int *)(p + 0x2C) == 0x10) {
            func_164360(o, p, dt);
        }
        func_164F68(o);
        s = (Slot *)&rec->h30;
        base = o->flags & 0x1420;
        alt = base | 1;
        f = base | 0x81;
        model = o->model;
        ent = (Ent *)(model->ents + o->b44 * 0x34);
        if (ent->w0C == 0) {
            f = alt;
        }
        if (ent->w10 != 0) {
            f |= 0x100;
        }
        if (ent->w14 != 0) {
            f |= 0x200;
        }
        if (model->b3F == 1) {
            f |= 0x800;
        }
        if (((unsigned int)o->flags >> 3) & 1) {
            f |= 0x400;
        }
        fl = f | 0x1010;
        if (func_0749E8(lo, hi, s->target) != 0) {
            dx = hi[0] - lo[0];
            dz = hi[2] - lo[2];
            if (dx > 8.0f || dz > 8.0f) {
                big = 1;
            } else {
                big = 0;
            }
            oa = s->b3 * 0x68;
            oa += (int)D_001DE578;
            old = (Pool *)oa;
            if (s->h0 != 0xFFFF) {
                func_0868F0(old, s->h0);
                s->h0 = 0xFFFF;
            }
            s->b3 = big;
            func_086308(&D_001DE578[big], s, lo, hi, fl);
            goto done;
        }
        oa2 = s->b3 * 0x68;
        oa2 += (int)D_001DE578;
        if (rec->h30 != 0xFFFF) {
            func_0868F0((Pool *)oa2, rec->h30);
            rec->h30 = 0xFFFF;
        }
    } else if (o->b45 == 2) {
        if (60.0f < o->f70) {
            o->b45 = 3;
        }
    } else if (o->b45 == 3) {
        func_1651D0(o);
    }
done:
    rec->b48 = o->b45;
}

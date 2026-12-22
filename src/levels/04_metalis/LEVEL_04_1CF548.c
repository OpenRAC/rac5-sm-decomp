/* RAC5 role
 * Symbol: func_1CF548
 * Name: HandleObjectDamage
 * Kind: descriptive
 * Subsystem: Moby / Damage reaction
 * Confidence: high
 * Behavior: Reacts to a hit on an object. It ignores hits while two linked
 *   records are active or while the object is in the end states 7 or 0x16,
 *   except for damage type 7. Types 6 and 7 set or clear a flag on the
 *   attached slot and type 0x0A removes the object. The damage is subtracted
 *   from the value at +0x6C and the hit direction is stored. When the value
 *   reaches zero the collision handle is released and state 0x16 starts,
 *   otherwise a cooldown of fifteen frames starts, a follow-up state is chosen
 *   and state 0x15 starts.
 * Evidence: func_0144D8 is the accepted builder of a horizontal hit
 *   direction, func_016E88 toggles the slot flag, func_098950 frees the handle
 *   in the pool, and func_07FAE8 tears the object down. The meaning of the
 *   damage types and the class of the object are not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1CF548; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1CF548 */
typedef struct Slot {
    char pad_00[0x18];
    unsigned char b18;
    char pad_19[3];
} Slot;

typedef struct Attach {
    char pad_00[0x58];
    Slot *slots;
} Attach;

typedef struct Hdr {
    Attach *w0;
    char pad_04[0x2C];
    int w30;
    char pad_34[8];
    int w3C;
    char pad_40[0xC];
    int w4C;
} Hdr;

typedef struct Handle {
    unsigned short h;
    char pad_02;
    unsigned char pool;
} Handle;

typedef struct Rec {
    Handle col;
    char pad_04[0x30];
    float sub[0xE];
    float health;
    char pad_70[4];
    int w74;
    unsigned char b78;
    char pad_79[2];
    unsigned char b7B;
} Rec;

typedef struct Obj {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0xE];
    Hdr *hdr;
    Rec *rec;
} Obj;

typedef struct Pool {
    char pad[0x68];
} Pool;

extern Pool D_00249EF8[];

extern void func_016E88(Obj *o, int a, Attach *b, unsigned char c);
extern void func_07FAE8(Obj *o, int a);
extern void func_0144D8(float *sub, Obj *o, float *a, float *b, Obj *c);
extern void func_098950(Pool *pool, unsigned int h);
extern void func_1D0C00(Obj *o, int s);
extern void func_080188(Obj *o, int a, float f0, int b, int c, float f1);
extern int rand(void);

static __inline__ void Free(Pool *pool, Handle *c)
{
    if (c->h != 0xFFFF) {
        func_098950(pool, c->h);
        c->h = 0xFFFF;
    }
}

static __inline__ void Release(Handle *c)
{
    Free(&D_00249EF8[c->pool], c);
}

static __inline__ void Place(float *sub, Obj *o, float *a, float *b, Obj *c)
{
    func_0144D8(sub, o, a, b, c);
    sub[3] = 0.0f;
}

static __inline__ float RandF(float lo, float hi)
{
    float d = hi - lo;

    return (float)rand() * 4.656612873077393e-10f * d + lo;
}

int func_1CF548(Obj *o, int ev, int flag, float *a, float *b, Obj *c, float damage)
{
    Hdr *hdr = o->hdr;
    Rec *rec = o->rec;
    Slot *slot;

    if (hdr->w30 != 0 || hdr->w4C != 0)
        return 1;
    if ((o->state == 0x16 || o->state == 7) && ev != 7)
        return 1;
    if (ev == 6 && rec->health > 0.0f) {
        func_016E88(o, 1, hdr->w0, rec->b78);
    } else if (ev != 7) {
        if (ev == 0xA) {
        remove:
            func_07FAE8(o, 1);
            return 3;
        }
    } else {
        func_016E88(o, 0, hdr->w0, rec->b78);
    }
    slot = &hdr->w0->slots[rec->b78];
    slot->b18 &= ~4;
    hdr->w3C = 0;
    rec->health -= damage;
    Place(rec->sub, o, a, b, c);
    if (rec->health <= 0.0f) {
        func_016E88(o, 0, hdr->w0, rec->b78);
        if (ev == 0xB)
            goto remove;
        Release(&o->rec->col);
        func_1D0C00(o, 0x16);
        return 3;
    }
    if (rec->w74 == 0) {
        rec->w74 = 0xF;
        if (o->state == 0x15) {
            if (flag)
                func_080188(o, 0xC, 0.125f, 0, 1, 0.0f);
        } else {
            if (o->state == 0xF || o->state == 0x10 || o->state == 0x14) {
                if (RandF(0.0f, 3.0f) == 0.0f)
                    rec->b7B = 0x11;
                else
                    rec->b7B = 0xF;
            } else if (o->state == 7) {
                rec->b7B = 0xD;
            } else {
                rec->b7B = o->state;
            }
            if (flag)
                func_1D0C00(o, 0x15);
        }
    }
    return 2;
}

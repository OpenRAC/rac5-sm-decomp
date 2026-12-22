/* RAC5 role
 * Symbol: func_154CA8
 * Name: HandleObjectDamage
 * Kind: descriptive
 * Subsystem: Moby / Damage reaction
 * Confidence: high
 * Behavior: Reacts to a hit on an object. It ignores hits in the end states
 *   7 and 0x16, except for damage type 7. Types 6 and 7 set or clear a flag on
 *   the attached slot. The damage is subtracted from the value at +0x60 and
 *   the hit direction is stored. When that value reaches zero the record is
 *   unlinked from its list and state 0x16 starts, while type 0x0B, and type
 *   0x0A at once, removes the slot from the group instead; the source object
 *   is then informed and 3 is returned. Otherwise a cooldown of fifteen frames
 *   starts, a follow-up animation is chosen and state 0x15 starts.
 * Evidence: The body has the same steps as the damage handler at 0x1BC688 of
 *   LEVEL_01, with a linked list where that one frees a collision handle.
 *   func_0155D8 toggles the slot flag, func_013F70 builds the hit direction
 *   and func_113708 adds an amount to the source object. The meaning of the
 *   damage types and the class of the object are not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x154CA8; one complete USA placement
 */

/* LEVEL_16.REL:0x154CA8 */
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
} Hdr;

typedef struct Rec Rec;
struct Rec {
    Rec *next;
    char pad_04[0x10];
    Rec *prev;
    char pad_18[0x10];
    float sub[0xE];
    float health;
    char pad_64[4];
    int w68;
    unsigned char b6C;
    char pad_6D[2];
    unsigned char b6F;
};

typedef struct Obj {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0xE];
    Hdr *hdr;
    Rec *rec;
} Obj;

extern void func_0155D8(Obj *o, int a, Attach *b, unsigned char c);
extern void func_013F70(float *sub, Obj *o, float *a, float *b, Obj *c);
extern void func_14B0E0(Attach *b, int slot);
extern void func_113708(Obj *c, int a);
extern void func_155FF8(Obj *o, int s);
extern void func_06FCA8(Obj *o, int a, float f0, int b, int c, float f1);
extern int rand(void);

static __inline__ void Unlink(Rec *n)
{
    if (n->prev != 0) {
        n->prev->next = n->next;
        if (n->next != 0)
            n->next->prev = n->prev;
        n->prev = 0;
    }
}

static __inline__ void Place(float *sub, Obj *o, float *a, float *b, Obj *c)
{
    func_013F70(sub, o, a, b, c);
    sub[3] = 0.0f;
}

static __inline__ float RandF(float lo, float hi)
{
    float d = hi - lo;

    return (float)rand() * 4.656612873077393e-10f * d + lo;
}

int func_154CA8(Obj *o, int ev, int flag, float *a, float *b, Obj *c, float damage)
{
    Hdr *hdr = o->hdr;
    Rec *rec = o->rec;
    Slot *slot;

    if ((o->state == 0x16 || o->state == 7) && ev != 7)
        return 1;
    if (ev == 6 && rec->health > 0.0f) {
        func_0155D8(o, 1, hdr->w0, rec->b6C);
    } else if (ev == 7) {
        func_0155D8(o, 0, hdr->w0, rec->b6C);
    } else if (ev == 0xA) {
        goto remove;
    }
    slot = &hdr->w0->slots[rec->b6C];
    slot->b18 &= ~4;
    rec->health -= damage;
    Place(rec->sub, o, a, b, c);
    if (rec->health <= 0.0f) {
        func_0155D8(o, 0, hdr->w0, rec->b6C);
        if (ev == 0xB) {
        remove:
            Unlink(rec);
            func_14B0E0(hdr->w0, rec->b6C);
            func_113708(c, 1);
            return 3;
        }
        Unlink(o->rec);
        func_155FF8(o, 0x16);
        func_113708(c, 1);
        return 3;
    }
    if (rec->w68 == 0) {
        rec->w68 = 0xF;
        if (o->state == 0x15) {
            if (flag)
                func_06FCA8(o, 0xC, 0.125f, 0, 1, 0.0f);
        } else {
            if (o->state == 0xF || o->state == 0x10 || o->state == 0x14) {
                if (RandF(0.0f, 3.0f) == 0.0f)
                    rec->b6F = 0x11;
                else
                    rec->b6F = 0xF;
            } else if (o->state == 7) {
                rec->b6F = 0xD;
            } else {
                rec->b6F = o->state;
            }
            if (flag)
                func_155FF8(o, 0x15);
        }
    }
    return 2;
}

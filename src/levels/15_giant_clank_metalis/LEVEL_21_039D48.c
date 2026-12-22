/* RAC5 role
 * Symbol: func_039D48
 * Name: ChooseNextPlayerState
 * Kind: inferred
 * Subsystem: Player / State selection
 * Confidence: medium
 * Behavior: Reads the input flags of a record and stores a requested state
 *   number at +0x102. The first button group requests state 0xE or 0x49 when a
 *   stored object field is set, or state 3 with the flags cleared when it is
 *   not. Otherwise the second button group may spawn an effect on the held
 *   object. A third flag requests state 0x24 after an optional change of the
 *   mode at +0x9A0, and a held object with matching sub-states requests 0x48.
 * Evidence: The flag masks depend on the mode word at +0x24 of D_00148C2C,
 *   as in the accepted interaction routine of this module that shares
 *   func_01DFC0, func_01DFF8 and the effect call func_065480 with D_00149294.
 *   The meaning of each state number is not established.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x039D48; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x039D48 */
typedef struct Pad {
    char pad_00[0x14];
    int w14;
    unsigned int flags;
    char pad_1C[4];
    float f20;
} Pad;

typedef struct Shared {
    char pad_00[0x24];
    int mode;
} Shared;

typedef struct Fx {
    char pad_00[0x14];
    float v14;
    float v18;
    float v1C;
    float v20;
} Fx;

typedef struct Player {
    char pad_000[0xC0];
    Pad pad;
    char pad_0E4[0x102 - 0xE4];
    short next;
    char pad_104[0x23C - 0x104];
    float f23C;
    char pad_240[0x5A4 - 0x240];
    char *w5A4;
    char pad_5A8[4];
    int w5AC;
    char pad_5B0[0x9A0 - 0x5B0];
    int w9A0;
    char pad_9A4[0x9CD - 0x9A4];
    unsigned char b9CD;
} Player;

extern Shared *D_00148C2C[1];
extern Fx *D_00149294;

extern int func_01F3F8(int value, int table);
extern int func_01E150(char *item);
extern int func_0F4F08(void);
extern void func_01E018(char *object, int value);
extern int func_01DFC0(char *record);
extern unsigned char func_01DFF8(char *object);
extern void func_065480(void *obj, void *rec, int e, int f, int g, int h, int i, int j, float a, float b, float c, float d);

static __inline__ void Spawn(void *a, Fx *rec)
{
    if (rec != 0)
        func_065480(a, rec, 0, 0, 0, 0, 0, 1, rec->v14, rec->v18, rec->v1C, rec->v20);
}

static __inline__ void Clear4000(Pad *p)
{
    unsigned int f = p->flags;

    if (D_00148C2C[0]->mode == 2)
        p->flags = f & ~0x4100;
    else
        p->flags = f & ~0x4000;
}

static __inline__ void Follow(Player *o, unsigned char ok)
{
    if (ok != 0 && func_01DFC0((char *)o) == 6 && func_01DFF8((char *)o) == 0xB) {
        o->next = 0x48;
    }
}

void func_039D48(Player *o)
{
    Pad *p = &o->pad;
    unsigned int f;

    if (p != 0) {
        f = p->flags;
        if (D_00148C2C[0]->mode == 2 ? (f & 0x4100) : (f & 0x4000)) {
            if (o->w5AC != 0) {
                if (o->f23C > 0.001f || (o->pad.w14 & 0x10) || o->pad.f20 > 0.0f) {
                    o->next = 0xE;
                } else {
                    o->next = 0x49;
                }
            } else {
                o->next = 3;
                Clear4000(p);
            }
        } else if (D_00149294 != 0 && o->w5A4 != 0) {
            f = p->flags;
            if ((D_00148C2C[0]->mode == 2 ? (f & 0x2200) : (f & 0x2000)) &&
                func_01F3F8(o->w9A0, -1) != 0 && func_01E150((char *)o) == 0) {
                Spawn(o->w5A4, D_00149294);
            }
        }
        if (p->flags & 0x8000) {
            if (o->w9A0 != 1 || ((int (*)(char *object))func_0F4F08)(o->w5A4) != 0) {
                if (o->w9A0 != 1) {
                    func_01E018((char *)o, 1);
                }
                o->next = 0x24;
                return;
            }
        }
        if (o->w5A4 != 0) {
            Follow(o, o->b9CD != 0 && o->w9A0 != 1);
        }
    }
}

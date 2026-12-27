/* RAC5 role
 * Symbol: func_137530
 * Name: UpdateTimedEffect
 * Kind: inferred
 * Subsystem: Effects
 * Confidence: medium
 * Behavior: Stores the mode and fires one of two effects when its countdown
 *   permits.
 * Evidence: Both Fire paths reset fD4 to 25. The effect identities are
 *   unknown.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x1387C0
 */

typedef struct Info { char pad[0x14]; float f14; float f18; float f1C; float f20; } Info;
typedef struct Sub { char pad[0xD4]; float fD4; char pad2[0x105 - 0xD8]; unsigned char b105; } Sub;
typedef struct Obj { char pad[0x58]; Sub *p58; } Obj;
extern Info *D_002E80B4;
extern Info *D_002E80B0;
extern void func_0733A8(Obj *o, Info *i, int e, int f, int g, int h, int j, int k, float a, float b, float c, float d);
static __inline__ void Fire(Obj *self, Info *p)
{
    if (p != 0)
        func_0733A8(self, p, 0, 0, 0, 0, 0, 1, p->f14, p->f18, p->f1C, p->f20);
}

void func_137530(Obj *self, unsigned char x, unsigned char mode)
{
    Sub *o = self->p58;

    switch (mode) {
    case 0:
        break;
    case 2:
        if (x < 2 && o->fD4 <= 0.0f) {
            Fire(self, D_002E80B4);
            o->fD4 = 25.0f;
        }
        break;
    case 1:
        if (x == 2 && o->fD4 <= 0.0f) {
            Fire(self, D_002E80B0);
            o->fD4 = 25.0f;
        }
        break;
    }
    o->b105 = mode;
}

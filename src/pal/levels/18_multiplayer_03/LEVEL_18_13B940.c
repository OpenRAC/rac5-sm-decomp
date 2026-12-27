/* RAC5 role
 * Symbol: func_13B940
 * Name: FireCrossbow
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Spends one use of the current crossbow variant, selects animation three and
 *   enters state eight. In levels seven and nine also promotes a status byte from 1
 *   through 63 to 128.
 * Evidence: The CrossbowGun update calls this helper. func_021710 selects item nine and
 *   the owner receives a timer of about 31.25. The status byte is unidentified.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x13CBE0
 */
struct Ent {
    char pad0[0xF8];
    int id;
};

struct Uses {
    char pad[0x40];
    int count;
};

struct Fx {
    struct Ent *ent;
    int mode;
};

struct Owner {
    char pad0[0x45];
    unsigned char state;
    char pad1[0x12];
    struct Fx *fx;
    char pad2[0x14];
    float f70;
};

extern const int D_001D1A20;
extern unsigned char D_001DFFB0[];
extern int func_021710(int a, int b);
extern void func_06F370(struct Owner *o, int a, int b, int c, float d, float e);

void func_13B940(struct Owner *o)
{
    struct Fx *p;
    struct Ent *g;
    int r;

    p = o->fx;
    g = p->ent;
    r = func_021710(9, g->id);
    ((struct Uses *)r)->count -= 1;
    o->f70 = 31.250624f;
    p->mode = 3;
    func_06F370(o, 3, 0, 1, 0.10000000149011612f, 0.0f);
    o->state = 8;
    if (D_001D1A20 == 7 && (unsigned int)(D_001DFFB0[0xD] - 1) < 0x3F) {
        D_001DFFB0[0xD] = 0x80;
    } else if (D_001D1A20 == 9 && (unsigned int)(D_001DFFB0[0xD] - 1) < 0x3F) {
        D_001DFFB0[0xD] = 0x80;
    }
}

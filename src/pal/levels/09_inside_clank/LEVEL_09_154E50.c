/* RAC5 role
 * Symbol: func_154E50
 * Name: FireCrossbow
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Spends one use of the current crossbow variant, selects animation three and
 *   enters state eight. In levels seven and nine also promotes a status byte from 1
 *   through 63 to 128.
 * Evidence: The CrossbowGun update calls this helper. func_023920 selects item nine and
 *   the owner receives a timer of about 31.25. The status byte is unidentified.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x156180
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

extern const int D_002043F0;
extern unsigned char D_002186B0[];
extern int func_023920(int a, int b);
extern void func_0797A8(struct Owner *o, int a, int b, int c, float d, float e);

void func_154E50(struct Owner *o)
{
    struct Fx *p;
    struct Ent *g;
    int r;

    p = o->fx;
    g = p->ent;
    r = func_023920(9, g->id);
    ((struct Uses *)r)->count -= 1;
    o->f70 = 31.250624f;
    p->mode = 3;
    func_0797A8(o, 3, 0, 1, 0.10000000149011612f, 0.0f);
    o->state = 8;
    if (D_002043F0 == 7 && (unsigned int)(D_002186B0[0xD] - 1) < 0x3F) {
        D_002186B0[0xD] = 0x80;
    } else if (D_002043F0 == 9 && (unsigned int)(D_002186B0[0xD] - 1) < 0x3F) {
        D_002186B0[0xD] = 0x80;
    }
}

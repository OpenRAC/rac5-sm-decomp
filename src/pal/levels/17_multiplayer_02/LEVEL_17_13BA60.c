/* RAC5 role
 * Symbol: func_13BA60
 * Name: FireCrossbow
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Spends one use of the current crossbow variant, selects animation three and
 *   enters state eight. In levels seven and nine also promotes a status byte from 1
 *   through 63 to 128.
 * Evidence: The CrossbowGun update calls this helper. func_021A48 selects item nine and
 *   the owner receives a timer of about 31.25. The status byte is unidentified.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x13CD10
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

extern const int D_001C3920;
extern unsigned char D_001D0F30[];
extern int func_021A48(int a, int b);
extern void func_0703D8(struct Owner *o, int a, int b, int c, float d, float e);

void func_13BA60(struct Owner *o)
{
    struct Fx *p;
    struct Ent *g;
    int r;

    p = o->fx;
    g = p->ent;
    r = func_021A48(9, g->id);
    ((struct Uses *)r)->count -= 1;
    o->f70 = 31.250624f;
    p->mode = 3;
    func_0703D8(o, 3, 0, 1, 0.10000000149011612f, 0.0f);
    o->state = 8;
    if (D_001C3920 == 7 && (unsigned int)(D_001D0F30[0xD] - 1) < 0x3F) {
        D_001D0F30[0xD] = 0x80;
    } else if (D_001C3920 == 9 && (unsigned int)(D_001D0F30[0xD] - 1) < 0x3F) {
        D_001D0F30[0xD] = 0x80;
    }
}

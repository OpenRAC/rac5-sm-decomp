/* RAC5 role
 * Symbol: func_17BC48
 * Name: ActivateFlamethrower
 * Kind: descriptive
 * Subsystem: Weapons / Flamethrower
 * Confidence: high
 * Behavior: Prepares the Flamethrower for use. It installs func_17CFF8 as
 *   the update hook, clears the 0x27C-byte state record, sets its value at
 *   0x278 to 12 or 3 depending on func_025468 for gadget 10, puts an effect id
 *   into the draw settings word, and sets two aim samples on the player. It
 *   returns 1.
 * Evidence: The body is the activate callback of Flamethrower. func_025468
 *   tests whether the upgrade level of a gadget is above 2, and func_06BAC0
 *   copies D_00236770 and D_00236780 with their blend values into the player
 *   at D_002088E4.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x17BC48; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x17BC48 */
typedef struct Hooks {
    char pad_00[0xDC];
    void (*update)(void *object);
} Hooks;

typedef struct State {
    char pad_00[0x278];
    float speed;
} State;

typedef struct Sub {
    char pad_00[0x74];
} Sub;

typedef struct Game {
    char pad_00[0xF8];
    int w_F8;
} Game;

typedef struct Obj {
    char pad_00[0x48];
    Hooks *hooks;
    char pad_4C[0x58 - 0x4C];
    State *state;
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;
    char pad_68[0x74 - 0x68];
    char sub[1];
} Obj;

extern void *memset(void *, int, unsigned int);
extern Game *D_002088E4;
extern unsigned int D_0021BE64[];
extern unsigned int D_002AD6C0[];
extern char D_00236770[];
extern char D_00236780[];
extern void func_17CFF8(void *object);
extern int func_025468(int a, int b);
extern void func_023C98(void *p, int a, int b, int c);
extern void func_06BAC0(void *blk, void *first, void *second, int mode, float fx, float fy, float fz);

int func_17BC48(Obj *o)
{
    State *st = o->state;

    o->hooks->update = func_17CFF8;
    memset(o->state, 0, 0x27C);
    if (func_025468(10, D_002088E4->w_F8) != 0)
        st->speed = 12.0f;
    else
        st->speed = 3.0f;
    D_0021BE64[0] = (D_0021BE64[0] & 0xF800FFFF) | (D_002AD6C0[0] << 16);
    func_023C98(o->sub, 10, D_002088E4->w_F8, -1);
    func_06BAC0(D_002088E4, D_00236770, D_00236780, 1, 0.6f, 0.4f, 3.0f);
    o->flags |= 0x40000;
    return 1;
}

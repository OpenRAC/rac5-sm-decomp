/* RAC5 role
 * Symbol: func_13FED0
 * Name: ActivateBlaster
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Initializes both tracks, clears the firing state and sets the initial
 *   interval to 0.4. Refreshes item availability and optionally creates a second
 *   blaster before returning success.
 * Evidence: The Blaster activation callback requests tracks 0x44 and 0x45 twice.
 *   func_024198 gates the extra object from func_141568.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x1411D8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad0[0xF8];
    int wF8;
} Player;

typedef struct {
    int w0;
    float f4;
    int w8;
    int wC;
    int w10[2];
    char pad18[0x40 - 0x18];
    char pad40[0x68 - 0x40];
    char pad68[0x8C - 0x68];
    char pad8C[0xB4 - 0x8C];
    int wB4;
    unsigned char bB8;
    unsigned char bB9;
    unsigned char bBA[2];
    int wBC;
} Child;

typedef struct {
    char pad0[0x46];
    unsigned char b46;
    char pad47[0x58 - 0x47];
    Child *child;
    char pad5C[0x74 - 0x5C];
    char rec74[1];
} Obj;

extern Player *D_001DE3E4[1];
extern char D_001F9188[];
extern char D_002066B0[];
extern char D_002066A0[];

extern void func_074CE0(char *a, int b, int c, int d, char *e);
extern void func_125188(char *p);
extern void func_1256B8(char *p);
extern void func_0229C8(char *record, int kind, int id, int flag);
extern int func_024198(int kind, int id);
extern int func_141568(Obj *o, Player *p);
extern void func_0679B8(Player *blk, char *first, char *second, int mode, float fx, float fy, float fz);

int func_13FED0(Obj *o)
{
    Child *c = o->child;
    unsigned int i;

    c->w0 = 0;
    func_074CE0((char *)c + 0x18, 0, 0x44, 0x45, D_001F9188);
    func_074CE0((char *)c + 0x40, 0, 0x44, 0x45, D_001F9188);
    func_125188((char *)c + 0x8C);
    func_1256B8((char *)c + 0x68);
    c->w8 = 0;
    c->f4 = (0.3333333432674408f * STEP);
    c->bB8 = 0;
    c->wBC = 0;
    c->bB9 = 0;
    o->b46 = 0;
    func_0229C8(o->rec74, 2, D_001DE3E4[0]->wF8, -1);
    if (func_024198(2, D_001DE3E4[0]->wF8) != 0) {
        c->wC = func_141568(o, D_001DE3E4[0]);
    } else {
        c->wC = 0;
    }
    for (i = 0; i < 2; i++) {
        c->w10[i] = 0;
        c->bBA[i] = 0;
    }
    c->wB4 = 0;
    func_0679B8(D_001DE3E4[0], D_002066B0, D_002066A0, 1, 0.6000000238418579f, 0.4000000059604645f, 20.0f);
    return 1;
}

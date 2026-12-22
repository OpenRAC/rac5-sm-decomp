/* RAC5 role
 * Symbol: func_1455C0
 * Name: BeeMineGlove::activate
 * Kind: recovered
 * Subsystem: Weapons / Bee Mine Glove
 * Confidence: high
 * Behavior: Activates the Bee Mine Glove. It clears the state record of the
 *   weapon, prepares the animation request at 0x1C of the record, sets the
 *   step to 0 and installs the event handler of the weapon in its class
 *   record. Two option bits are cleared or set after two availability tests
 *   for gadget 6 and the current item, the throw settings are stored with
 *   three floats, and the flags of the item are refreshed with a level of -1.
 *   Finally flag 0x40000 of the object is set and 1 is returned.
 * Evidence: The class table of the module names this function as the
 *   activate callback of BeeMineGlove. func_077FC8 fills an animation request,
 *   func_024B68 is the availability test that func_0235A0 also uses, and
 *   D_00145968 is the handler. The names of the option bits are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1455C0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1455C0 */
typedef struct Rec {
    char pad0[0x1C];
    char blk[0x2C];
} Rec;

typedef struct Cfg {
    char pad[0xF8];
    int f8;
} Cfg;

typedef struct Hdl {
    char pad[0xDC];
    void *handler;
} Hdl;

typedef struct Obj {
    char pad0[0x48];
    Hdl *hdl;
    char pad1[0x58 - 0x4C];
    Rec *rec;
    char pad2[0x64 - 0x5C];
    unsigned int flags64;
    char pad3[0x74 - 0x68];
    unsigned short opts;
} Obj;

extern void *memset(void *p, int c, unsigned int n);
extern Cfg *D_0020CC64;
extern char D_00228488[];
extern char D_00235B00[];
extern char D_00235B10[];
extern char D_00145968[];

extern void func_077FC8(void *p, int a, int b, int c, void *d);
extern int func_024B68(int a, int b, int c);
extern void func_069740(float a, float b, float c, Cfg *cfg, void *p, void *q, int z);
extern void func_0235A0(void *p, int a, int b, int c);

int func_1455C0(Obj *o)
{
    Cfg *cfg;
    Rec *rec;

    rec = o->rec;
    memset(rec, 0, 0x48);
    func_077FC8(rec->blk, 1, 0x44, 0x45, D_00228488);
    cfg = D_0020CC64;
    *((unsigned char *)o + 0x46) = 0;
    o->hdl->handler = D_00145968;
    if (func_024B68(6, 0xD, cfg->f8)) {
        o->opts = o->opts & 0xFFFD;
    } else {
        o->opts = o->opts | 2;
    }
    if (func_024B68(6, 0xE, cfg->f8)) {
        o->opts = o->opts & 0xFFFB;
    } else {
        o->opts = o->opts | 4;
    }
    func_069740(1.2f, 0.3f, 10.0f, D_0020CC64, D_00235B00, D_00235B10, 0);
    func_0235A0(&o->opts, 6, cfg->f8, -1);
    o->flags64 = o->flags64 | 0x40000;
    return 1;
}

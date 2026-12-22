/* RAC5 role
 * Symbol: func_12BAB0
 * Name: SetupEquipmentObject
 * Kind: inferred
 * Subsystem: Multiplayer / Equipment
 * Confidence: medium
 * Behavior: Clears the 0x48-byte record of an object, fills a block inside
 *   it, clears its mode byte and installs D_0012BE58 as a handler. Sets two
 *   option bits from two slot queries, submits one effect with fixed factors,
 *   fills the state bits for kind 6, sets flag 0x40000 and returns 1.
 * Evidence: func_020E28 is the routine that writes the state bits of one
 *   equipment kind. The two queries ask for kind 6, slots 13 and 14, with the
 *   column stored at +0xF8 of the shared record. The effect and the kind
 *   itself are not identified.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x12BAB0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_19:0x12BAB0 -- placement copy of LEVEL_01_146130.c: clears and sets up the control record, installs its handler and mirrors two settings into the flags. */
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
extern Cfg *D_001A3294;
extern char D_001C54B8[];
extern char D_001D22C0[];
extern char D_001D22D0[];
extern char D_0012BE58[];

extern void func_069348(void *p, int a, int b, int c, void *d);
extern int func_0222A0(int a, int b, int c);
extern void func_05CD70(float a, float b, float c, Cfg *cfg, void *p, void *q, int z);
extern void func_020E28(void *p, int a, int b, int c);

int func_12BAB0(Obj *o)
{
    Cfg *cfg;
    Rec *rec;

    rec = o->rec;
    memset(rec, 0, 0x48);
    func_069348(rec->blk, 1, 0x44, 0x45, D_001C54B8);
    cfg = D_001A3294;
    *((unsigned char *)o + 0x46) = 0;
    o->hdl->handler = D_0012BE58;
    if (func_0222A0(6, 0xD, cfg->f8)) {
        o->opts = o->opts & 0xFFFD;
    } else {
        o->opts = o->opts | 2;
    }
    if (func_0222A0(6, 0xE, cfg->f8)) {
        o->opts = o->opts & 0xFFFB;
    } else {
        o->opts = o->opts | 4;
    }
    func_05CD70(1.2f, 0.3f, 10.0f, D_001A3294, D_001D22C0, D_001D22D0, 0);
    func_020E28(&o->opts, 6, cfg->f8, -1);
    o->flags64 = o->flags64 | 0x40000;
    return 1;
}

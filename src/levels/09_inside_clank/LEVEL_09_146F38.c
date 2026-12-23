/* RAC5 role
 * Symbol: func_146F38
 * Name: BlitzGun::activate
 * Kind: recovered
 * Subsystem: Weapons / Blitz Gun
 * Confidence: high
 * Behavior: Activates the Blitz Gun. It clears its record and sets its frame
 *   step to 1/6, prepares the animation request, installs the callback that
 *   draws the glow, and refreshes the availability flags of the item part. It
 *   then resets the glow record, puts two texture numbers into the key words
 *   of the shot effect and sends the view settings of the weapon to the
 *   player. Returns 1.
 * Evidence: The class table of the module names this function as the
 *   activate callback of BlitzGun. func_148BB8 draws two glow sprites at the
 *   weapon, func_0229C8 rewrites the flag bits of an item record for a gadget,
 *   here number 3, func_148EE0 fills a record of color, size and a zero word,
 *   and func_0679B8 copies the settings. D_001F0DD0 and D_001F0DD4 receive the
 *   numbers in their middle bits.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x146F38; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x146F38 */
typedef struct Rec {
    int w0;
    float f4;
    int w8;
    int wC;
    int w10;
    unsigned char b14;
    char pad_15[3];
    char sub[0x28];
    int w40;
    int w44;
    char blk48[0x18];
    int w60;
} Rec;

typedef struct Block {
    char pad_00[0xDC];
    void (*callback)(void *object);
} Block;

typedef struct Obj {
    char pad_00[0x48];
    Block *block;
    char pad_4C[0xC];
    Rec *rec;
    char pad_5C[0x18];
    char anim_74[1];
} Obj;

typedef struct {
    char pad_00[0x38];
    unsigned int w38;
    char pad_3C[0x74];
    unsigned int wB0;
} Src;

extern char D_001F9188[];
extern char D_00206C30[];
extern char D_001F0DC0[];
extern unsigned int D_001F0DD0;
extern unsigned int D_001F0DD4;
extern Src D_0027F540;
extern char *D_001DE3E4[1];

extern int func_074CE0(char *sub, int a, int b, int c, char *table);
extern void func_0229C8(void *p, int a, int b, int c);
extern void func_148EE0(char *p);
extern void func_148BB8(void *object);
extern void func_0679B8(void *blk, char *first, char *second, int mode, float fx, float fy, float fz);

int func_146F38(Obj *o)
{
    Rec *r;

    r = o->rec;
    r->w0 = 0;
    r->w8 = 0;
    r->wC = 0;
    r->w40 = 0;
    r->w60 = 0;
    r->f4 = 0.16666999459266663f;
    func_074CE0(r->sub, 0, 0x44, 0x45, D_001F9188);
    r->w10 = 0;
    r->b14 = 0;
    r->w44 = 0;
    o->block->callback = func_148BB8;
    func_0229C8(o->anim_74, 3, *(int *)(D_001DE3E4[0] + 0xF8), -1);
    func_148EE0(r->blk48);
    D_001F0DD0 = (D_001F0DD0 & 0xF800FFFF) | (D_0027F540.w38 << 16);
    D_001F0DD4 = (D_001F0DD4 & 0xF800FFFF) | (D_0027F540.wB0 << 16);
    func_0679B8(D_001DE3E4[0], D_00206C30, D_001F0DC0, 1, 0.6000000238418579f, 0.4000000059604645f, 10.0f);
    return 1;
}

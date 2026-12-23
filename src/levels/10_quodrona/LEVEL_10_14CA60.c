/* RAC5 role
 * Symbol: func_14CA60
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
 *   activate callback of BlitzGun. func_14E6E0 draws two glow sprites at the
 *   weapon, func_023038 rewrites the flag bits of an item record for a gadget,
 *   here number 3, func_14EA08 fills a record of color, size and a zero word,
 *   and func_069BE8 copies the settings. D_0020FF48 and D_0020FF4C receive the
 *   numbers in their middle bits.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x14CA60; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x14CA60 */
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

extern char D_00218508[];
extern char D_00226228[];
extern char D_0020FF38[];
extern unsigned int D_0020FF48;
extern unsigned int D_0020FF4C;
extern Src D_002A11C0;
extern char *D_001FD5E4[1];

extern int func_078878(char *sub, int a, int b, int c, char *table);
extern void func_023038(void *p, int a, int b, int c);
extern void func_14EA08(char *p);
extern void func_14E6E0(void *object);
extern void func_069BE8(void *blk, char *first, char *second, int mode, float fx, float fy, float fz);

int func_14CA60(Obj *o)
{
    Rec *r;

    r = o->rec;
    r->w0 = 0;
    r->w8 = 0;
    r->wC = 0;
    r->w40 = 0;
    r->w60 = 0;
    r->f4 = 0.16666999459266663f;
    func_078878(r->sub, 0, 0x44, 0x45, D_00218508);
    r->w10 = 0;
    r->b14 = 0;
    r->w44 = 0;
    o->block->callback = func_14E6E0;
    func_023038(o->anim_74, 3, *(int *)(D_001FD5E4[0] + 0xF8), -1);
    func_14EA08(r->blk48);
    D_0020FF48 = (D_0020FF48 & 0xF800FFFF) | (D_002A11C0.w38 << 16);
    D_0020FF4C = (D_0020FF4C & 0xF800FFFF) | (D_002A11C0.wB0 << 16);
    func_069BE8(D_001FD5E4[0], D_00226228, D_0020FF38, 1, 0.6000000238418579f, 0.4000000059604645f, 10.0f);
    return 1;
}

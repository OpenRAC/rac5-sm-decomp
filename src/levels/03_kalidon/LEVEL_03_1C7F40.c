/* RAC5 role
 * Symbol: func_1C7F40
 * Name: Sproutomatic_Activate
 * Kind: descriptive
 * Subsystem: Weapons / Sproutomatic
 * Confidence: medium
 * Behavior: Activates the Sproutomatic. It creates up to eight parts of the
 *   ribbon D_003B3490, installs func_1C81B8 as the frame callback of the
 *   object, gives the slot in D_00221D80 its value from D_002B2CAC when it is
 *   still -1, and clears the word at 0x0C of the state record. It then stores
 *   two vectors, a flag and the numbers 1.2, 0.3 and 10 in the block at
 *   D_0020CC64 and returns 1.
 * Evidence: The class table names this function Sproutomatic::activate.
 *   func_06A560 creates the parts, and func_1C81B8 moves and draws the same
 *   ribbon in each frame. func_069740 copies the vectors D_00242B68 and
 *   D_00230D58 and the numbers; other weapons call it too. What the block and
 *   the slot stand for is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1C7F40; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1C7F40 */
typedef struct {
    char pad00[0xDC];
    void *callback;
} Block;

typedef struct {
    char pad00[0xC];
    int w0C;
} Rec;

typedef struct {
    char pad00[0x48];
    Block *block;
    char pad4C[0xC];
    Rec *rec;
} Obj;

typedef struct {
    char pad00[0xC];
    int slot;
} Shared;

extern char D_003B3490[];
extern Shared D_00221D80;
extern int D_002B2CAC;
extern void *D_0020CC64[1];
extern char D_00242B68[];
extern char D_00230D58[];
extern void func_06A560(char *a);
extern void func_1C81B8(void *object);
extern void func_069740(void *blk, char *first, char *second, int mode, float fx, float fy, float fz);

int func_1C7F40(Obj *o)
{
    func_06A560(D_003B3490);
    o->block->callback = func_1C81B8;
    if (D_00221D80.slot == -1)
        D_00221D80.slot = D_002B2CAC;
    o->rec->w0C = 0;
    func_069740(D_0020CC64[0], D_00242B68, D_00230D58, 1, 1.2000000476837158f, 0.30000001192092896f, 10.0f);
    return 1;
}

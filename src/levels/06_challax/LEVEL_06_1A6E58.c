/* RAC5 role
 * Symbol: func_1A6E58
 * Name: Sproutomatic_Activate
 * Kind: descriptive
 * Subsystem: Weapons / Sproutomatic
 * Confidence: medium
 * Behavior: Activates the Sproutomatic. It creates up to eight parts of the
 *   ribbon D_00384DE0, installs func_1A70D0 as the frame callback of the
 *   object, gives the slot in D_001F7D70 its value from D_00284BAC when it is
 *   still -1, and clears the word at 0x0C of the state record. It then stores
 *   two vectors, a flag and the numbers 1.2, 0.3 and 10 in the block at
 *   D_001E34E4 and returns 1.
 * Evidence: The class table names this function Sproutomatic::activate.
 *   func_068998 creates the parts, and func_1A70D0 moves and draws the same
 *   ribbon in each frame. func_067B78 copies the vectors D_002154F0 and
 *   D_00206CD8 and the numbers; other weapons call it too. What the block and
 *   the slot stand for is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1A6E58; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x1A6E58 */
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

extern char D_00384DE0[];
extern Shared D_001F7D70;
extern int D_00284BAC;
extern void *D_001E34E4[1];
extern char D_002154F0[];
extern char D_00206CD8[];
extern void func_068998(char *a);
extern void func_1A70D0(void *object);
extern void func_067B78(void *blk, char *first, char *second, int mode, float fx, float fy, float fz);

int func_1A6E58(Obj *o)
{
    func_068998(D_00384DE0);
    o->block->callback = func_1A70D0;
    if (D_001F7D70.slot == -1)
        D_001F7D70.slot = D_00284BAC;
    o->rec->w0C = 0;
    func_067B78(D_001E34E4[0], D_002154F0, D_00206CD8, 1, 1.2000000476837158f, 0.30000001192092896f, 10.0f);
    return 1;
}

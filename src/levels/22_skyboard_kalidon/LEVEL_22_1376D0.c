/* RAC5 role
 * Symbol: func_1376D0
 * Name: Sproutomatic_Activate
 * Kind: descriptive
 * Subsystem: Weapons / Sproutomatic
 * Confidence: medium
 * Behavior: Activates the Sproutomatic. It creates up to eight parts of the
 *   ribbon D_002E80D0, installs func_137948 as the frame callback of the
 *   object, gives the slot in D_00166908 its value from D_001ED9EC when it is
 *   still -1, and clears the word at 0x0C of the state record. It then stores
 *   two vectors, a flag and the numbers 1.2, 0.3 and 10 in the block at
 *   D_00153964 and returns 1.
 * Evidence: The class table names this function Sproutomatic::activate.
 *   func_060EF0 creates the parts, and func_137948 moves and draws the same
 *   ribbon in each frame. func_0609C0 copies the vectors D_0017BF80 and
 *   D_001752D8 and the numbers; other weapons call it too. What the block and
 *   the slot stand for is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x1376D0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x1376D0 */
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

extern char D_002E80D0[];
extern Shared D_00166908;
extern int D_001ED9EC;
extern void *D_00153964[1];
extern char D_0017BF80[];
extern char D_001752D8[];
extern void func_060EF0(char *a);
extern void func_137948(void *object);
extern void func_0609C0(void *blk, char *first, char *second, int mode, float fx, float fy, float fz);

int func_1376D0(Obj *o)
{
    func_060EF0(D_002E80D0);
    o->block->callback = func_137948;
    if (D_00166908.slot == -1)
        D_00166908.slot = D_001ED9EC;
    o->rec->w0C = 0;
    func_0609C0(D_00153964[0], D_0017BF80, D_001752D8, 1, 1.2000000476837158f, 0.30000001192092896f, 10.0f);
    return 1;
}

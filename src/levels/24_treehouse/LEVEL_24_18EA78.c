/* RAC5 role
 * Symbol: func_18EA78
 * Name: Sproutomatic_Activate
 * Kind: descriptive
 * Subsystem: Weapons / Sproutomatic
 * Confidence: medium
 * Behavior: Activates the Sproutomatic. It creates up to eight parts of the
 *   ribbon D_00361FA8, installs func_18ECF0 as the frame callback of the
 *   object, gives the slot in D_001D9C40 its value from D_00263CEC when it is
 *   still -1, and clears the word at 0x0C of the state record. It then stores
 *   two vectors, a flag and the numbers 1.2, 0.3 and 10 in the block at
 *   D_001C5264 and returns 1.
 * Evidence: The class table names this function Sproutomatic::activate.
 *   func_065218 creates the parts, and func_18ECF0 moves and draws the same
 *   ribbon in each frame. func_064408 copies the vectors D_001F3FE8 and
 *   D_001E8BD8 and the numbers; other weapons call it too. What the block and
 *   the slot stand for is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x18EA78; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x18EA78 */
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

extern char D_00361FA8[];
extern Shared D_001D9C40;
extern int D_00263CEC;
extern void *D_001C5264[1];
extern char D_001F3FE8[];
extern char D_001E8BD8[];
extern void func_065218(char *a);
extern void func_18ECF0(void *object);
extern void func_064408(void *blk, char *first, char *second, int mode, float fx, float fy, float fz);

int func_18EA78(Obj *o)
{
    func_065218(D_00361FA8);
    o->block->callback = func_18ECF0;
    if (D_001D9C40.slot == -1)
        D_001D9C40.slot = D_00263CEC;
    o->rec->w0C = 0;
    func_064408(D_001C5264[0], D_001F3FE8, D_001E8BD8, 1, 1.2000000476837158f, 0.30000001192092896f, 10.0f);
    return 1;
}

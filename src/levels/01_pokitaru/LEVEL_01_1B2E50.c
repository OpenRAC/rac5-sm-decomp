/* RAC5 role
 * Symbol: func_1B2E50
 * Name: Sproutomatic_Activate
 * Kind: descriptive
 * Subsystem: Weapons / Sproutomatic
 * Confidence: medium
 * Behavior: Activates the Sproutomatic. It creates up to eight parts of the
 *   ribbon D_003981B0, installs func_1B30C8 as the frame callback of the
 *   object, gives the slot in D_00208DC0 its value from D_00297E2C when it is
 *   still -1, and clears the word at 0x0C of the state record. It then stores
 *   two vectors, a flag and the numbers 1.2, 0.3 and 10 in the block at
 *   D_001F45E4 and returns 1.
 * Evidence: The class table names this function Sproutomatic::activate.
 *   func_06BBD8 creates the parts, and func_1B30C8 moves and draws the same
 *   ribbon in each frame. func_06ADB8 copies the vectors D_00227770 and
 *   D_00217E58 and the numbers; other weapons call it too. What the block and
 *   the slot stand for is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1B2E50; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1B2E50 */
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

extern char D_003981B0[];
extern Shared D_00208DC0;
extern int D_00297E2C;
extern void *D_001F45E4[1];
extern char D_00227770[];
extern char D_00217E58[];
extern void func_06BBD8(char *a);
extern void func_1B30C8(void *object);
extern void func_06ADB8(void *blk, char *first, char *second, int mode, float fx, float fy, float fz);

int func_1B2E50(Obj *o)
{
    func_06BBD8(D_003981B0);
    o->block->callback = func_1B30C8;
    if (D_00208DC0.slot == -1)
        D_00208DC0.slot = D_00297E2C;
    o->rec->w0C = 0;
    func_06ADB8(D_001F45E4[0], D_00227770, D_00217E58, 1, 1.2000000476837158f, 0.30000001192092896f, 10.0f);
    return 1;
}

/* RAC5 role
 * Symbol: func_056328
 * Name: ResetFlightState
 * Kind: inferred
 * Subsystem: Vehicle / Reset
 * Confidence: medium
 * Behavior: Resets the flight record D_002063F8: sets one value to 150,
 *   clears six fields, and looks up seven sounds by their signatures. Adjusts
 *   volume and range values of three of these sounds when they are found. The
 *   argument, the player in the known caller, is not read.
 * Evidence: func_11AEE0 returns a sound resource for a signature; the
 *   changed values 0.7, 0.5 and 50 lie at the volume and distance fields of
 *   the sound record. The player start-up function calls this function with
 *   the player. What the value 150 means is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x056328; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x056328 */
typedef struct {
    char pad0[0x14];
    float f14;
    float f18;
    float f1C;
    char pad20[8];
    float f28;
} Res;
typedef struct {
    char pad0[0x130];
    float f130;
    char pad134[0x164 - 0x134];
    int i164;
    int i168;
    int i16C;
    int i170;
    char pad174[0x17C - 0x174];
    Res *r17C;
    Res *r180;
    Res *r184;
    Res *r188;
    Res *r18C;
    Res *r190;
    Res *r194;
    char pad198[0x1A8 - 0x198];
    int i1A8;
    char pad1AC[0x1B4 - 0x1AC];
    char c1B4;
} Blk;
extern Blk D_002063F8;
extern struct GDE_Sound *func_11AEE0(unsigned hash);

void func_056328(void *unused)
{
    D_002063F8.f130 = 150.0f;
    D_002063F8.i164 = 0;
    D_002063F8.i16C = 0;
    D_002063F8.i170 = 0;
    D_002063F8.i168 = 0;
    D_002063F8.c1B4 = 0;
    D_002063F8.i1A8 = 0;
    D_002063F8.r180 = ((Res *)func_11AEE0(0x5ED91096));
    D_002063F8.r184 = ((Res *)func_11AEE0(0xE8900CF2));
    D_002063F8.r188 = ((Res *)func_11AEE0(0x8AB0DADE));
    D_002063F8.r17C = ((Res *)func_11AEE0(0x3F95B3F2));
    D_002063F8.r18C = ((Res *)func_11AEE0(0xF19932D9));
    if (D_002063F8.r18C) {
        D_002063F8.r18C->f14 = 0.7f;
        D_002063F8.r18C->f28 = 0.5f;
    }
    D_002063F8.r190 = ((Res *)func_11AEE0(0x327E39BB));
    if (D_002063F8.r190) {
        D_002063F8.r190->f14 = 0.7f;
        D_002063F8.r190->f28 = 0.5f;
    }
    D_002063F8.r194 = ((Res *)func_11AEE0(0x2971520F));
    if (D_002063F8.r194) {
        D_002063F8.r194->f1C = 50.0f;
        D_002063F8.r194->f18 = 50.0f;
    }
}

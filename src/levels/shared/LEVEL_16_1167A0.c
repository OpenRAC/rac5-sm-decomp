/* RAC5 role
 * Symbol: func_1167A0
 * Name: UpdateFixedCameras
 * Kind: inferred
 * Subsystem: Multiplayer / Camera
 * Confidence: medium
 * Behavior: Per-frame step of the fixed cameras of both players. For each
 *   player it selects the camera and the view record. When the view has been
 *   shown once, its counter is zero and the player is in action 4 or 5, it
 *   installs the fixed view if it is not active, sets two pairs of camera
 *   values and stores a vertical angle of 31.5 degrees in the record.
 * Evidence: func_000BF0 and func_001498 select the records by number,
 *   func_05D640 returns 0 for the actions 4 and 5, func_112CE8 gives the
 *   player, func_000D28 returns the callback in a slot and func_116B50
 *   installs func_116A60. func_003480 and func_003740 store the pairs in the
 *   camera record. What the two actions are is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1167A0, LEVEL_17.REL + 0x115F00,
 *   LEVEL_18.REL + 0x115548 and 2 more placements of this source; 5 complete
 *   USA placements share this behavior
 */

/* Update the two registered slots. The sound wrapper passes its handles
 * in the integer registers and its coefficients in the float registers. */
typedef struct {
    char pad0[8];
    float v;
    char pad1[0x4C - 0xC];
    unsigned char flag;
    char pad2[3];
    int n;
    char pad3[4];
} Ent;
extern Ent D_002DFB78[2];
extern void func_000BF0(int i);
extern void func_001498(int i);
extern int func_112CE8(int i);
extern int func_05D640(int x);
extern void *func_000D28(int x);
extern void *func_116A60(float *horizontal, float *vertical, int slot, void *record);
extern void func_116B50(int i);
extern void update_sound_ee(void *first, float x, float y, void *second)
    __asm__("func_003480");
extern void func_003740(float a, float b);

typedef struct {
    unsigned char flag;
    char pad[3];
    int n;
    char rest[0x58 - 8];
} Tail;

void func_1167A0(void)
{
    unsigned i;
    Tail *e;
    char *base;
    base = (char *)D_002DFB78;
    e = (Tail *)(base + 0x4C);
    for (i = 0; i < 2; i++, e++) {
        func_000BF0(i);
        func_001498(i);
        if (e->n == 0 && e->flag != 0 && func_05D640(func_112CE8(i)) == 0) {
            if (func_000D28(0) != (void *)func_116A60)
                func_116B50(i);
            update_sound_ee((void *)0x14, 0.4f, 1.0f, (void *)2);
            func_003740(0.7f, 1.0f);
            *(float *)((char *)e - 0x44) = 0.54977876f;
        }
        e->flag = 1;
    }
}

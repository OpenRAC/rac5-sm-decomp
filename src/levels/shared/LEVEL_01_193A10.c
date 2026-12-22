/* RAC5 role
 * Symbol: func_193A10
 * Name: ResetMootatorCharge
 * Kind: descriptive
 * Subsystem: Weapons / Mootator
 * Confidence: medium
 * Behavior: Resets the charge of the weapon object when it is a Mootator:
 *   clears the target words and the sound flag of its data, sets the value at
 *   0x2C to -1 and clears the word at 0x70. Objects of another class are left
 *   alone. The second argument, the current charge, is not read.
 * Evidence: The class key 0xECFD0651 is compared first. The update function
 *   of the Mootator calls this function with its charge when the shot is over.
 *   The names of the cleared fields are inferred from that function.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x193A10, LEVEL_02.REL + 0x1A90C0,
 *   LEVEL_03.REL + 0x19A070 and 13 more placements of this source; 16 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x193A10 */
typedef struct {
    char pad[0x24];
    int f24;
} Mid;

typedef struct {
    char pad[0x8];
    int i8;
    int iC;
    char pad2[0x1C];
    float f2C;
    char pad3[0x1C];
    char b4C;
} Sub;

typedef struct {
    char pad[0x40];
    Mid *f40;
    char pad2[0x14];
    Sub *f58;
    char pad3[0x14];
    int f70;
} Obj;

void func_193A10(Obj *a0, float unused)
{
    if (a0->f40->f24 == 0xECFD0651) {
        Sub *s = a0->f58;

        s->i8 = 0;
        s->f2C = -1.0f;
        s->b4C = 0;
        s->iC = 0;
        a0->f70 = 0;
    }
}

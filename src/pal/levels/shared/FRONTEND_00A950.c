/* RAC5 role
 * Symbol: func_00A950
 * Name: InitFadeSlot
 * Kind: descriptive
 * Subsystem: Front end
 * Confidence: medium
 * Behavior: Set both fade times to 38, zero the progress fields and set the last two
 *   flags to zero and one.
 * Evidence: func_00AA98 selects a 24-byte entry in D_001230C8, the same table used by
 *   func_00AB70 for screen fades. The initial value 0x80 is unexplained.
 * Scope: SCES_550.19, FRONTEND.REL + 0x00AEB0
 */
struct Vec {
    int f00;
    char f04;
    char f05;
    char pad06[2];
    int f08;
    int f0C;
    int f10;
    char f14;
    char f15;
};

void func_00A950(struct Vec *v)
{
    v->f00 = 0x80;
    v->f04 = 0x26;
    v->f05 = 0x26;
    v->f08 = 0;
    v->f0C = 0;
    v->f10 = 0;
    v->f14 = 0;
    v->f15 = 1;
}

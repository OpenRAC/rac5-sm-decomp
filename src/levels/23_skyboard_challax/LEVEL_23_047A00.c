/* RAC5 role
 * Symbol: func_047A00
 * Name: ResetPlayerAction
 * Kind: inferred
 * Subsystem: Player / State
 * Confidence: medium
 * Behavior: Resets the action fields of an object, sets both action
 *   halfwords to 1, and puts it into state 1 with func_021D70 unless it is
 *   there already. It copies the current position into the vector at 0x554,
 *   starts pose 0x15 and clears D_001C7B8C and the 30 words of D_002060B0.
 * Evidence: func_021D70 is the accepted state change and func_046DF0 stores
 *   a pose index and starts it with a blend time of 0.2. What the 30 cleared
 *   words hold is not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x047A00; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x047A00 */
struct Obj {
    char pad0[0x30];
    float pos[3];
    char pad3C[0xCC];
    short s108;
    short s10A;
    char pad10C[0x430];
    int i53C;
    char pad540[4];
    int i544;
    int i548;
    int i54C;
    int i550;
    float p554[3];
    char pad560[4];
    int i564;
    int i568;
    char pad56C[0x434];
    int i9A0;
};
extern int D_001C7B8C;
extern int D_002060B0[30];
extern void func_021D70(struct Obj *o, int a);
extern int func_046DF0(struct Obj *o, unsigned int index, float blend, int first, int second, float rate);

void func_047A00(struct Obj *o)
{
    unsigned int i;
    float *src;
    float *dst;
    o->s108 = 1;
    o->s10A = 1;
    o->i53C = 1;
    o->i544 = 0;
    o->i548 = 0;
    o->i54C = 0;
    o->i550 = 0;
    o->i564 = 0;
    o->i568 = 0;
    if (o->i9A0 != 1)
        func_021D70(o, 1);
    src = o->pos;
    dst = o->p554;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    func_046DF0(o, 0x15, 0.2f, 0, 1, 0.0f);
    D_001C7B8C = 0;
    for (i = 0; i < 30; i++)
        D_002060B0[i] = 0;
}

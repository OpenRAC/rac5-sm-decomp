/* RAC5 role
 * Symbol: func_1AEBE8
 * Name: PromptForTransition
 * Kind: descriptive
 * Subsystem: Player / Input
 * Confidence: medium
 * Behavior: Shows text 0x1639 inside the trigger. Input bit 0x1000 starts state one
 *   with 25 frames left. Outside, a player check can select state four.
 * Evidence: The volume test gates the prompt and input read. The destination is
 *   unclear.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x1B00B0
 */
extern char *func_01ACB0(void);
struct TriggerVolume;
extern int func_08B060(const struct TriggerVolume *volume, const float *point);
extern char *func_138860(int a0);
extern void func_0BBDB8(int mode, const char *text, const char *secondary,
                        void *arg3);
extern unsigned int func_08E8B8(int a0);
extern void func_08E718(int a0);
extern void func_0D0928(int a0);
extern unsigned int func_03D480(unsigned char *g);
extern unsigned char D_0024C650[];

void func_1AEBE8(unsigned char *o)
{
    unsigned char *s;
    const float *point;
    int v;
    unsigned int rv;

    s = *(unsigned char **)(o + 0x54);
    point = (const float *)func_01ACB0();
    v = func_08B060(*(const struct TriggerVolume **)(s + 8), point);
    if (v != 0) {
        func_0BBDB8(0, func_138860(0x1639), 0, 0);
        rv = func_08E8B8(2);
        if ((rv & 0x1000) != 0) {
            func_08E718(0x200);
            o[0x45] = 1;
            *(float *)(o + 0x70) = 25.0f;
            func_0D0928(0x3C);
        }
    } else {
        rv = func_03D480(D_0024C650) & 0xFF;
        if (rv != 0) {
            o[0x45] = 4;
        }
    }
}

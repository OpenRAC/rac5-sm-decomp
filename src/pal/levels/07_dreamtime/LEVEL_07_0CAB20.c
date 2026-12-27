/* RAC5 role
 * Symbol: func_0CAB20
 * Name: RouteCardStatus
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AA2 while the card is busy. Once ready, uses the result and menu
 *   mode to choose the next state or show 0x1AA4 with choice 0x164B.
 * Evidence: func_135BF8 gates the result from func_135CA8. D_00214EB0 selects between
 *   states 18 and 30 for a nonzero result.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CB8A8
 */
extern unsigned char D_00214EB0;
extern unsigned char D_00214EC8;
extern unsigned char D_00214ED0;
extern int func_135BF8(int a);
extern int func_1354B0(int a);
extern void func_0D8FB0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D8FE8(int a);
extern int func_135CA8(void);
extern int func_1367E8(void);
extern int func_135D90(void);
extern int func_0D9AC0(void);
extern void func_1386E0(int *p, int a1);
extern void func_136010(int value);
extern void func_138710(char *record);
extern void func_135FB8(void);
extern int func_135D18(void);
extern int func_0D94A0(int key, int state, int arg);

void func_0CAB20(int *self)
{
    if (func_135BF8(1) != 0) {
        func_0D8FB0(0, (const char *)(func_1354B0(0x1AA2)), 0, 0);
        func_0D8FE8(4);
        return;
    }
    if (func_135CA8() == 0) {
        if (func_1367E8() != 0) {
            D_00214ED0 = 0;
            func_135D90();
            func_0D9AC0();
        }
        if (D_00214EB0 != 0) {
            func_1386E0(self, 0x1F);
        }
    } else if (D_00214EB0 != 0) {
        func_135FB8();
        func_135D18();
        func_1386E0(self, 0x12);
        return;
    } else {
        func_0D94A0(2, 0x1AA4, 0x164B);
        D_00214EC8 = 1;
        func_135FB8();
        func_135D18();
        func_1386E0(self, 0x1E);
        func_136010(1);
        return;
    }
    func_136010(1);
    if (D_00214EB0 == 0) {
        func_138710((char *)self);
    }
}

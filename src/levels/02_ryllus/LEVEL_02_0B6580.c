/* USA LEVEL_02.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0AFC70.c
   (LEVEL_01.REL 0x0AFC70, matched in PR #475), placed at 0x0B6580. Calls and data
   use this module's local addresses. */
extern unsigned char D_00210DB4;
extern int D_00210DB0;
extern unsigned int D_00334AA0[];
extern unsigned int D_00334BA8[];

struct ScreenConfig {
    char pad[0x1c6c];
    int resource;
};
extern struct ScreenConfig *D_00208C2C;

extern void func_0B6540(void);
extern void func_0AFF48(void);
extern void func_0DD720(int, int);
extern void func_0DE490(int, int);
extern void func_0AC888(void);
extern void func_0BBD10(void *);
extern void func_0B9E20(void);
extern int func_0AD430(int, float *);
extern int func_0ACFB0(void);
extern int func_0AD2B0(unsigned int);
extern int func_0AD2C8(void);
extern void func_0D0950(void);
extern void func_0BD7D0(void);
extern void func_0B8AF8(void);
extern void func_0B8F60(void);
extern void func_0BC2E8(void);
extern void func_0BB6F0(void);
extern void func_0DD078(void);
extern void func_0DDFF0(void);
extern void func_0B9238(void);
extern void func_0B9AA8(void);
extern void func_0BCFB0(void);
extern void func_0B7D80(void);
extern void func_0BC5D8(void);
extern void func_0E1B28(void);
extern void func_137C80(unsigned int *);

void func_0AFC70(char *position)
{
    func_0B6540();
    func_0AFF48();
    func_0DD720(240, 136);
    func_0DE490(240, 136);
    func_0AC888();
    D_00210DB0 = 0;
    D_00210DB4 = 0;
    func_0BBD10(0);
    func_0B9E20();
    func_0AD430(D_00208C2C->resource, (float *)position);
    func_0ACFB0();
    if (!func_0AD2B0(D_00208C2C->resource))
        func_0AD2C8();
    func_0D0950();
    func_0BD7D0();
    func_0B8AF8();
    func_0B8F60();
    func_0BC2E8();
    func_0BB6F0();
    func_0DD078();
    func_0DDFF0();
    func_0B9238();
    func_0B9AA8();
    func_0BCFB0();
    func_0B7D80();
    func_0BC5D8();
    func_0E1B28();
    func_137C80(D_00334AA0);
    func_137C80(D_00334BA8);
}

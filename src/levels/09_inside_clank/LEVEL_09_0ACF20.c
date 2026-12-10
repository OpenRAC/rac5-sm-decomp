/* USA LEVEL_09.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0AFC70.c
   (LEVEL_01.REL 0x0AFC70, matched in PR #475), placed at 0x0ACF20. Calls and data
   use this module's local addresses. */
extern unsigned char D_001E5BF4;
extern int D_001E5BF0;
extern unsigned int D_00304D20[];
extern unsigned int D_00304E28[];

struct ScreenConfig {
    char pad[0x1c6c];
    int resource;
};
extern struct ScreenConfig *D_001DDDAC;

extern void func_0ACEE0(void);
extern void func_0A68E8(void);
extern void func_0D4040(int, int);
extern void func_0D4DB0(int, int);
extern void func_0A3228(void);
extern void func_0B26B0(void *);
extern void func_0B07C0(void);
extern int func_0A3DD0(int, float *);
extern int func_0A3950(void);
extern int func_0A3C50(unsigned int);
extern int func_0A3C68(void);
extern void func_0C72F0(void);
extern void func_0B4170(void);
extern void func_0AF498(void);
extern void func_0AF900(void);
extern void func_0B2C88(void);
extern void func_0B2090(void);
extern void func_0D3998(void);
extern void func_0D4910(void);
extern void func_0AFBD8(void);
extern void func_0B0448(void);
extern void func_0B3950(void);
extern void func_0AE720(void);
extern void func_0B2F78(void);
extern void func_0D8448(void);
extern void func_12A868(unsigned int *);

void func_0AFC70(char *position)
{
    func_0ACEE0();
    func_0A68E8();
    func_0D4040(240, 136);
    func_0D4DB0(240, 136);
    func_0A3228();
    D_001E5BF0 = 0;
    D_001E5BF4 = 0;
    func_0B26B0(0);
    func_0B07C0();
    func_0A3DD0(D_001DDDAC->resource, (float *)position);
    func_0A3950();
    if (!func_0A3C50(D_001DDDAC->resource))
        func_0A3C68();
    func_0C72F0();
    func_0B4170();
    func_0AF498();
    func_0AF900();
    func_0B2C88();
    func_0B2090();
    func_0D3998();
    func_0D4910();
    func_0AFBD8();
    func_0B0448();
    func_0B3950();
    func_0AE720();
    func_0B2F78();
    func_0D8448();
    func_12A868(D_00304D20);
    func_12A868(D_00304E28);
}

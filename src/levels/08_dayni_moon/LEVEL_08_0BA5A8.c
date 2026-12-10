/* USA LEVEL_08.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0AFC70.c
   (LEVEL_01.REL 0x0AFC70, matched in PR #475), placed at 0x0BA5A8. Calls and data
   use this module's local addresses. */
extern unsigned char D_00244CB4;
extern int D_00244CB0;
extern unsigned int D_0036C820[];
extern unsigned int D_0036C928[];

struct ScreenConfig {
    char pad[0x1c6c];
    int resource;
};
extern struct ScreenConfig *D_0023CB2C;

extern void func_0BA568(void);
extern void func_0B3F70(void);
extern void func_0E1D50(int, int);
extern void func_0E2AD0(int, int);
extern void func_0B0870(void);
extern void func_0C01D8(void *);
extern void func_0BE2E8(void);
extern int func_0B1418(int, float *);
extern int func_0B0F98(void);
extern int func_0B1298(unsigned int);
extern int func_0B12B0(void);
extern void func_0D4F68(void);
extern void func_0C1DB0(void);
extern void func_0BCD70(void);
extern void func_0BD280(void);
extern void func_0C08C8(void);
extern void func_0BFBB8(void);
extern void func_0E16A0(void);
extern void func_0E2630(void);
extern void func_0BD5C0(void);
extern void func_0BDF70(void);
extern void func_0C1590(void);
extern void func_0BBDA8(void);
extern void func_0C0BB8(void);
extern void func_0E6168(void);
extern void func_142E08(unsigned int *);

void func_0AFC70(char *position)
{
    func_0BA568();
    func_0B3F70();
    func_0E1D50(240, 136);
    func_0E2AD0(240, 136);
    func_0B0870();
    D_00244CB0 = 0;
    D_00244CB4 = 0;
    func_0C01D8(0);
    func_0BE2E8();
    func_0B1418(D_0023CB2C->resource, (float *)position);
    func_0B0F98();
    if (!func_0B1298(D_0023CB2C->resource))
        func_0B12B0();
    func_0D4F68();
    func_0C1DB0();
    func_0BCD70();
    func_0BD280();
    func_0C08C8();
    func_0BFBB8();
    func_0E16A0();
    func_0E2630();
    func_0BD5C0();
    func_0BDF70();
    func_0C1590();
    func_0BBDA8();
    func_0C0BB8();
    func_0E6168();
    func_142E08(D_0036C820);
    func_142E08(D_0036C928);
}

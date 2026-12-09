/* USA LEVEL_06.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0AFC70.c
   (LEVEL_01.REL 0x0AFC70, matched in PR #475), placed at 0x0AA440. Calls and data
   use this module's local addresses. */
extern unsigned char D_001EACF4;
extern int D_001EACF0;
extern unsigned int D_0030A320[];
extern unsigned int D_0030A428[];

struct ScreenConfig {
    char pad[0x1c6c];
    int resource;
};
extern struct ScreenConfig *D_001E2EAC;

extern void func_0AA400(void);
extern void func_0A3E08(void);
extern void func_0D1690(int, int);
extern void func_0D2400(int, int);
extern void func_0A0748(void);
extern void func_0AFC28(void *);
extern void func_0ADD50(void);
extern int func_0A12F0(int, float *);
extern int func_0A0E70(void);
extern int func_0A1170(unsigned int);
extern int func_0A1188(void);
extern void func_0C4940(void);
extern void func_0B1790(void);
extern void func_0AC9B8(void);
extern void func_0ACE90(void);
extern void func_0B0200(void);
extern void func_0AF620(void);
extern void func_0D0FE8(void);
extern void func_0D1F60(void);
extern void func_0AD168(void);
extern void func_0AD9D8(void);
extern void func_0B0EC8(void);
extern void func_0ABC40(void);
extern void func_0B04F0(void);
extern void func_0D5A98(void);
extern void func_127F58(unsigned int *);

void func_0AFC70(char *position)
{
    func_0AA400();
    func_0A3E08();
    func_0D1690(240, 136);
    func_0D2400(240, 136);
    func_0A0748();
    D_001EACF0 = 0;
    D_001EACF4 = 0;
    func_0AFC28(0);
    func_0ADD50();
    func_0A12F0(D_001E2EAC->resource, (float *)position);
    func_0A0E70();
    if (!func_0A1170(D_001E2EAC->resource))
        func_0A1188();
    func_0C4940();
    func_0B1790();
    func_0AC9B8();
    func_0ACE90();
    func_0B0200();
    func_0AF620();
    func_0D0FE8();
    func_0D1F60();
    func_0AD168();
    func_0AD9D8();
    func_0B0EC8();
    func_0ABC40();
    func_0B04F0();
    func_0D5A98();
    func_127F58(D_0030A320);
    func_127F58(D_0030A428);
}

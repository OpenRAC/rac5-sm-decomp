/* USA LEVEL_03.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0AFC70.c
   (LEVEL_01.REL 0x0AFC70, matched in PR #475), placed at 0x0AF9F0. Calls and data
   use this module's local addresses. */
extern unsigned char D_00214474;
extern int D_00214470;
extern unsigned int D_00338420[];
extern unsigned int D_00338528[];

struct ScreenConfig {
    char pad[0x1c6c];
    int resource;
};
extern struct ScreenConfig *D_0020C62C;

extern void func_0AF9B0(void);
extern void func_0A93B8(void);
extern void func_0D6B78(int, int);
extern void func_0D78E8(int, int);
extern void func_0A5CF8(void);
extern void func_0B51E8(void *);
extern void func_0B32F8(void);
extern int func_0A68A0(int, float *);
extern int func_0A6420(void);
extern int func_0A6720(unsigned int);
extern int func_0A6738(void);
extern void func_0C9E28(void);
extern void func_0B6CA8(void);
extern void func_0B1FD0(void);
extern void func_0B2438(void);
extern void func_0B57C0(void);
extern void func_0B4BC8(void);
extern void func_0D64D0(void);
extern void func_0D7448(void);
extern void func_0B2710(void);
extern void func_0B2F80(void);
extern void func_0B6488(void);
extern void func_0B11F0(void);
extern void func_0B5AB0(void);
extern void func_0DAF80(void);
extern void func_12FC98(unsigned int *);

void func_0AFC70(char *position)
{
    func_0AF9B0();
    func_0A93B8();
    func_0D6B78(240, 136);
    func_0D78E8(240, 136);
    func_0A5CF8();
    D_00214470 = 0;
    D_00214474 = 0;
    func_0B51E8(0);
    func_0B32F8();
    func_0A68A0(D_0020C62C->resource, (float *)position);
    func_0A6420();
    if (!func_0A6720(D_0020C62C->resource))
        func_0A6738();
    func_0C9E28();
    func_0B6CA8();
    func_0B1FD0();
    func_0B2438();
    func_0B57C0();
    func_0B4BC8();
    func_0D64D0();
    func_0D7448();
    func_0B2710();
    func_0B2F80();
    func_0B6488();
    func_0B11F0();
    func_0B5AB0();
    func_0DAF80();
    func_12FC98(D_00338420);
    func_12FC98(D_00338528);
}

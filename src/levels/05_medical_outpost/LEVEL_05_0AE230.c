/* USA LEVEL_05.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0AFC70.c
   (LEVEL_01.REL 0x0AFC70, matched in PR #475), placed at 0x0AE230. Calls and data
   use this module's local addresses. */
extern unsigned char D_001EB174;
extern int D_001EB170;
extern unsigned int D_00309460[];
extern unsigned int D_00309568[];

struct ScreenConfig {
    char pad[0x1c6c];
    int resource;
};
extern struct ScreenConfig *D_001E332C;

extern void func_0AE1F0(void);
extern void func_0A7BF8(void);
extern void func_0D5338(int, int);
extern void func_0D60A8(int, int);
extern void func_0A4538(void);
extern void func_0B39A8(void *);
extern void func_0B1AD0(void);
extern int func_0A50E0(int, float *);
extern int func_0A4C60(void);
extern int func_0A4F60(unsigned int);
extern int func_0A4F78(void);
extern void func_0C85E8(void);
extern void func_0B5468(void);
extern void func_0B07A8(void);
extern void func_0B0C10(void);
extern void func_0B3F80(void);
extern void func_0B33A0(void);
extern void func_0D4C90(void);
extern void func_0D5C08(void);
extern void func_0B0EE8(void);
extern void func_0B1758(void);
extern void func_0B4C48(void);
extern void func_0AFA30(void);
extern void func_0B4270(void);
extern void func_0D9740(void);
extern void func_12D248(unsigned int *);

void func_0AFC70(char *position)
{
    func_0AE1F0();
    func_0A7BF8();
    func_0D5338(240, 136);
    func_0D60A8(240, 136);
    func_0A4538();
    D_001EB170 = 0;
    D_001EB174 = 0;
    func_0B39A8(0);
    func_0B1AD0();
    func_0A50E0(D_001E332C->resource, (float *)position);
    func_0A4C60();
    if (!func_0A4F60(D_001E332C->resource))
        func_0A4F78();
    func_0C85E8();
    func_0B5468();
    func_0B07A8();
    func_0B0C10();
    func_0B3F80();
    func_0B33A0();
    func_0D4C90();
    func_0D5C08();
    func_0B0EE8();
    func_0B1758();
    func_0B4C48();
    func_0AFA30();
    func_0B4270();
    func_0D9740();
    func_12D248(D_00309460);
    func_12D248(D_00309568);
}

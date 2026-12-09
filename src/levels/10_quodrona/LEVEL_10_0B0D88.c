/* USA LEVEL_10.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0AFC70.c
   (LEVEL_01.REL 0x0AFC70, matched in PR #475), placed at 0x0B0D88. Calls and data
   use this module's local addresses. */
extern unsigned char D_00204DF4;
extern int D_00204DF0;
extern unsigned int D_003269A0[];
extern unsigned int D_00326AA8[];

struct ScreenConfig {
    char pad[0x1c6c];
    int resource;
};
extern struct ScreenConfig *D_001FCFAC;

extern void func_0B0D48(void);
extern void func_0AA750(void);
extern void func_0D81D0(int, int);
extern void func_0D8F40(int, int);
extern void func_0A7090(void);
extern void func_0B65D8(void *);
extern void func_0B46E8(void);
extern int func_0A7C38(int, float *);
extern int func_0A77B8(void);
extern int func_0A7AB8(unsigned int);
extern int func_0A7AD0(void);
extern void func_0CB480(void);
extern void func_0B8140(void);
extern void func_0B3300(void);
extern void func_0B3828(void);
extern void func_0B6BB0(void);
extern void func_0B5FB8(void);
extern void func_0D7B28(void);
extern void func_0D8AA0(void);
extern void func_0B3B00(void);
extern void func_0B4370(void);
extern void func_0B7878(void);
extern void func_0B2588(void);
extern void func_0B6EA0(void);
extern void func_0DC5D8(void);
extern void func_12F730(unsigned int *);

void func_0AFC70(char *position)
{
    func_0B0D48();
    func_0AA750();
    func_0D81D0(240, 136);
    func_0D8F40(240, 136);
    func_0A7090();
    D_00204DF0 = 0;
    D_00204DF4 = 0;
    func_0B65D8(0);
    func_0B46E8();
    func_0A7C38(D_001FCFAC->resource, (float *)position);
    func_0A77B8();
    if (!func_0A7AB8(D_001FCFAC->resource))
        func_0A7AD0();
    func_0CB480();
    func_0B8140();
    func_0B3300();
    func_0B3828();
    func_0B6BB0();
    func_0B5FB8();
    func_0D7B28();
    func_0D8AA0();
    func_0B3B00();
    func_0B4370();
    func_0B7878();
    func_0B2588();
    func_0B6EA0();
    func_0DC5D8();
    func_12F730(D_003269A0);
    func_12F730(D_00326AA8);
}

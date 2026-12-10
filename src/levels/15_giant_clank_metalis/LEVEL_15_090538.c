/* USA LEVEL_15.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0AFC70.c
   (LEVEL_01.REL 0x0AFC70, matched in PR #475), placed at 0x090538. Calls and data
   use this module's local addresses. */
extern unsigned char D_00150A74;
extern int D_00150A70;
extern unsigned int D_002355E0[];
extern unsigned int D_002356E8[];

struct ScreenConfig {
    char pad[0x1c6c];
    int resource;
};
extern struct ScreenConfig *D_00148C2C;

extern void func_0904F8(void);
extern void func_089F00(void);
extern void func_0B73D0(int, int);
extern void func_0B8140(int, int);
extern void func_086840(void);
extern void func_0959A0(void *);
extern void func_093DD8(void);
extern int func_0873E8(int, float *);
extern int func_086F68(void);
extern int func_087268(unsigned int);
extern int func_087280(void);
extern void func_0AA688(void);
extern void func_0973D0(void);
extern void func_092AB0(void);
extern void func_092F18(void);
extern void func_095F78(void);
extern void func_095398(void);
extern void func_0B6D28(void);
extern void func_0B7CA0(void);
extern void func_0931F0(void);
extern void func_093A60(void);
extern void func_096BB0(void);
extern void func_091D38(void);
extern void func_0961D8(void);
extern void func_0BB7D8(void);
extern void func_0F0798(unsigned int *);

void func_0AFC70(char *position)
{
    func_0904F8();
    func_089F00();
    func_0B73D0(240, 136);
    func_0B8140(240, 136);
    func_086840();
    D_00150A70 = 0;
    D_00150A74 = 0;
    func_0959A0(0);
    func_093DD8();
    func_0873E8(D_00148C2C->resource, (float *)position);
    func_086F68();
    if (!func_087268(D_00148C2C->resource))
        func_087280();
    func_0AA688();
    func_0973D0();
    func_092AB0();
    func_092F18();
    func_095F78();
    func_095398();
    func_0B6D28();
    func_0B7CA0();
    func_0931F0();
    func_093A60();
    func_096BB0();
    func_091D38();
    func_0961D8();
    func_0BB7D8();
    func_0F0798(D_002355E0);
    func_0F0798(D_002356E8);
}

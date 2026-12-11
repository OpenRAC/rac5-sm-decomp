/* USA LEVEL_08.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0B23A0.c
   (LEVEL_01.REL 0x0B23A0, matched in PR #475), placed at 0x0BCF28. Calls and data
   use this module's local addresses. */
typedef struct {
    char pad00[4];
    int active;
    int points;
    int label;
    int color;
} Slot;

typedef struct {
    char pad00[8];
    short x;
    short padA;
    short y;
    short padE;
} Rect;

extern Slot D_00376C08[4];
extern char D_0025B448[];
extern void func_0B9D38(int id, int a, int b, int c, unsigned int field, float f0, float f1, float f2, float f3);
extern void func_0B35C8(int color);
extern void func_0B35D8(unsigned int color);
extern int sprintf(char *buf, const char *fmt, ...);
extern int func_0B9040(int id, Rect *r, float f);
extern void func_0B57D8(short x, short y, char *s);
extern void func_0B7E58(int label, Rect *r, unsigned int color);

static __inline__ void Fx(int id, int a)
{
    func_0B9D38(id, a, 0, 0, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
}

void func_0B23A0(void)
{
    Rect r;
    char buf[16];
    unsigned int i;
    int color;

    i = 0;
    do {
        if (D_00376C08[i].active != 0) {
            color = D_00376C08[i].color;
            Fx(i + 0x307, 0);
            Fx(i + 0x30B, 0);
            func_0B35C8(color);
            Fx(i + 0x30F, 4);
            func_0B35D8(0xFFFFFFFF);
            sprintf(buf, D_0025B448, D_00376C08[i].points);
            func_0B9040(i + 0x3A, &r, 0.0f);
            func_0B57D8(r.x, r.y, buf);
            func_0B9040(i + 0x36, &r, 0.0f);
            func_0B7E58(D_00376C08[i].label, &r, 0xFFFFFFFF);
        }
        i++;
    } while (i < 4);
}

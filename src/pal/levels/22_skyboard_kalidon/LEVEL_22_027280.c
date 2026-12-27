/* RAC5 role
 * Symbol: func_027280
 * Name: DrawOverlayModel
 * Kind: descriptive
 * Subsystem: Graphics / Draw list
 * Confidence: high
 * Behavior: Draw a 512 by 416 background rectangle, advance the model by 1/25 s and
 *   render it at a uniform scale. Restore the previous matrix afterward.
 * Evidence: func_026ED0 sets up the screen projection. Gum_Scale uses the same factor on
 *   all axes before DrawMeshDetail draws the selected mesh.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x027330
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad0[8];
    float f8;
    float fC;
} Info;

typedef struct {
    char pad0[0x1C];
    Info *f1C;
} Inner;

typedef struct {
    int f0;
    Inner *f4;
} Holder;

typedef struct {
    char pad0[0x4C];
    int f4C;
    char pad1[0xA0 - 0x50];
    float fA0;
    unsigned short fA4;
    char pad2[0xA8 - 0xA6];
    Holder *fA8;
} Obj;

extern char db_dlist[];
extern int D_001913E0;

extern void *memset(void *p, int c, unsigned n);
extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_PushMatrix(void) __asm__("PushMatrix__Q34scee3Psp3Gumv");
extern void Gum_PopMatrix(void) __asm__("PopMatrix__Q34scee3Psp3Gumv");
extern void Gum_LoadMatrix(void *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void Gum_Scale(Vec3 *v) __asm__("Scale__Q34scee3Psp3GumPC14ScePspFVector3");
extern void dlib_displist_set_blend_state(void *dl, unsigned long state) __asm__("dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl");

extern void func_08F238(int a);
extern void func_08F0F8(int a, int b);
extern void func_08F100(int a, int b);
extern void func_08F108(int a, int b);
extern void func_08EF88(int a);
extern void func_08F220(int a, int b, int c);
extern void func_08F240(int a, int b, int c, int d, int e);
extern void func_090600(int a, int b, int c);
extern void func_090720(int a, int b);
extern void func_090A78(int a);
extern void func_090C28(int a);
extern void func_0939D0(int a, int b, int c, int d, int e, int f);
extern void func_07D550(int a);
extern void func_07CFF0(void);
extern void func_07A378(void *m, int a, int b, float f);
extern void func_07A5B8(void *m);
extern void func_07D040(void);
extern void func_07D970(void);
extern void func_08F118(float a, float b);
extern void func_079768(char *a, int b, int c, int d, int e, int f, int g, int h, float f0, float f1, float f2);

void func_027280(Obj *o)
{
    char *m;
    Info *info;
    Vec3 t;
    Vec3 v;

    func_08F238(0);
    m = (char *)o + 0x40;
    func_08F0F8(1, 1);
    func_08F100(0, 1);
    func_08F108(0, 0);
    func_08EF88(9);
    func_08EF88(4);
    func_08EF88(0);
    func_08F220(6, 0, 0xFF);
    func_08F240(0, 2, 3, 0, 0);
    func_090600(1, 0, 1);
    func_090720(1, 1);
    func_090A78(1);
    func_090C28(1);
    dlib_displist_set_blend_state(*(void **)(db_dlist + 0x54), 0x44);
    func_0939D0(0, 0, 0x200, 0x1A0, 0xFF0000, 0);
    func_090720(1, 2);
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    Gum_LoadMatrix(o);
    Gum_UpdateMatrix();
    func_07D550(-1);
    func_07CFF0();
    func_07A378(m, 0, 0, (1.0f / 25.0f));
    func_07A5B8(m);
    func_07D040();
    func_07D970();
    info = o->fA8->f4->f1C;
    memset(&v, 0, sizeof v);
    v.x = o->fA0;
    v.y = o->fA0;
    v.z = o->fA0;
    t = v;
    Gum_Scale(&t);
    func_08F118(info->f8, -info->fC);
    func_079768((char *)o->fA8->f4, D_001913E0, o->f4C, o->fA4, 1, 0, 0, 0, 0.0f, 0.0f, 0.125f);
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}

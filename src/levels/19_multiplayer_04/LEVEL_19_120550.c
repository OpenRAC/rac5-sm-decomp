/* RAC5 role
 * Symbol: func_120550
 * Name: DrawPreviewModel
 * Kind: descriptive
 * Subsystem: Interface / Model preview
 * Confidence: medium
 * Behavior: Draws the model of a menu entry with its own render state and
 *   camera. It sets the draw state, loads the transform of the entry and a
 *   fixed view, applies the lights and the uniform size of the entry,
 *   optionally sets a clip rectangle, draws the mesh and restores the
 *   matrices. Nothing is drawn for one model while a save bit is not set.
 * Evidence: The Gum calls set the model and the view matrix, func_07E600
 *   sets the lights, func_0970A8 the clip rectangle and func_0774F0 draws a
 *   mesh. LEVEL_17:0x11F838 calls it for the entries of the badge menu.
 *   func_08F710 is empty here and receives the number 6.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x120550; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x120550 */
typedef struct { float x, y, z; } Vec3;

extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_PushMatrix(void) __asm__("PushMatrix__Q34scee3Psp3Gumv");
extern void Gum_PopMatrix(void) __asm__("PopMatrix__Q34scee3Psp3Gumv");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void Gum_LoadMatrix(float *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_LoadIdentity(void) __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void Gum_LookAt(float *eye, float *center, float *up) __asm__("LookAt__Q34scee3Psp3GumPC14ScePspFVector3N21");
extern void Gum_Scale(Vec3 *v) __asm__("Scale__Q34scee3Psp3GumPC14ScePspFVector3");
extern void *memset(void *p, int c, unsigned int n);

extern float D_001BD180[4];
extern float D_001BD190[4];
extern float D_001BD1A0[4];
extern int D_001A5584;

extern unsigned char func_024C08(int index, unsigned char mask);
extern void func_08F718(int arg0);
extern void func_08F5D8(int arg0, int arg1);
extern void func_08F5E0(int arg0, int arg1);
extern void func_08F5E8(int arg0, int arg1);
extern void func_08F460(int bit);
extern void func_08F700(int arg0, int arg1, int arg2);
extern void func_08F720(int arg0, int arg1, int arg2, int arg3, int arg4);
extern void func_08F4F0(short arg0);
extern void func_08F710(int);
extern void func_08F480(unsigned int bit);
extern void func_07E600(int a, int b, int c, int d);
extern void func_0970A8(unsigned short *values);
extern void func_0774F0(void *m, int a, int b, int c, int d, int e, int f);
extern void func_097028(void);
extern void func_0A2A58(void *obj, void *values, int a, int b);

typedef struct { char pad[4]; int f4; char pad8[0x20 - 8]; int f20; } Info;
void func_120550(char *obj, unsigned short *values)
{
    Vec3 t;
    Vec3 v;
    float *mat;

    if (((Info *)*(char **)(obj + 0xAC))->f20 == (int)0x8E3943E3 && func_024C08(0, 0xFF) == 0) {
        func_08F718(0);
        mat = (float *)(obj + 0x5C);
        func_08F5D8(1, 1);
        func_08F5E0(0, 1);
        func_08F5E8(0, 0);
        func_08F460(9);
        func_08F460(4);
        func_08F460(0);
        func_08F700(6, 0, 0xFF);
        func_08F720(0, 2, 3, 0, 0);
        func_08F4F0(0);
        func_08F460(1);
        func_08F710(6);
        func_08F480(5);
        Gum_MatrixMode(2);
        Gum_PushMatrix();
        Gum_LoadMatrix(mat);
        Gum_MatrixMode(1);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_LookAt(D_001BD180, D_001BD190, D_001BD1A0);
        func_07E600((int)(obj + 0x8C), 2, 0, 0);
        memset(&v, 0, 12);
        v.x = *(float *)(obj + 0xA4);
        v.y = v.x;
        v.z = v.x;
        t = v;
        Gum_Scale(&t);
        if (values != 0)
            func_0970A8(values);
        D_001A5584 = *(int *)(obj + 0xA0);
        func_0774F0(mat, ((Info *)*(char **)(obj + 0xAC))->f4, 0, 0xFFFF, 1, 0, 0);
        Gum_MatrixMode(1);
        Gum_PopMatrix();
        Gum_UpdateMatrix();
        Gum_MatrixMode(2);
        Gum_PopMatrix();
        Gum_UpdateMatrix();
        if (values != 0)
            func_097028();
    } else {
        func_0A2A58(obj, values, 0, 0);
    }
}

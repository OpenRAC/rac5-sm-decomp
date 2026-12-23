/* RAC5 role
 * Symbol: func_11ECA0
 * Name: DrawPreviewModel
 * Kind: descriptive
 * Subsystem: Interface / Model preview
 * Confidence: medium
 * Behavior: Draws the model of a menu entry with its own render state and
 *   camera. It sets the draw state, loads the transform of the entry and a
 *   fixed view, applies the lights and the uniform size of the entry,
 *   optionally sets a clip rectangle, draws the mesh and restores the
 *   matrices. Nothing is drawn for one model while a save bit is not set.
 * Evidence: The Gum calls set the model and the view matrix, func_07DA98
 *   sets the lights, func_096828 the clip rectangle and func_076988 draws a
 *   mesh. LEVEL_17:0x11F838 calls it for the entries of the badge menu.
 *   func_08EE90 is empty here and receives the number 6.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x11ECA0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x11ECA0 */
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

extern float D_001BD488[4];
extern float D_001BD498[4];
extern float D_001BD4A8[4];
extern int D_001A5884;

extern unsigned char func_024610(int index, unsigned char mask);
extern void func_08EE98(int arg0);
extern void func_08ED58(int arg0, int arg1);
extern void func_08ED60(int arg0, int arg1);
extern void func_08ED68(int arg0, int arg1);
extern void func_08EBE0(int bit);
extern void func_08EE80(int arg0, int arg1, int arg2);
extern void func_08EEA0(int arg0, int arg1, int arg2, int arg3, int arg4);
extern void func_08EC70(short arg0);
extern void func_08EE90(int);
extern void func_08EC00(unsigned int bit);
extern void func_07DA98(int a, int b, int c, int d);
extern void func_096828(unsigned short *values);
extern void func_076988(void *m, int a, int b, int c, int d, int e, int f);
extern void func_0967A8(void);
extern void func_0A21D8(void *obj, void *values, int a, int b);

typedef struct { char pad[4]; int f4; char pad8[0x20 - 8]; int f20; } Info;
void func_11ECA0(char *obj, unsigned short *values)
{
    Vec3 t;
    Vec3 v;
    float *mat;

    if (((Info *)*(char **)(obj + 0xAC))->f20 == (int)0x8E3943E3 && func_024610(0, 0xFF) == 0) {
        func_08EE98(0);
        mat = (float *)(obj + 0x5C);
        func_08ED58(1, 1);
        func_08ED60(0, 1);
        func_08ED68(0, 0);
        func_08EBE0(9);
        func_08EBE0(4);
        func_08EBE0(0);
        func_08EE80(6, 0, 0xFF);
        func_08EEA0(0, 2, 3, 0, 0);
        func_08EC70(0);
        func_08EBE0(1);
        func_08EE90(6);
        func_08EC00(5);
        Gum_MatrixMode(2);
        Gum_PushMatrix();
        Gum_LoadMatrix(mat);
        Gum_MatrixMode(1);
        Gum_PushMatrix();
        Gum_LoadIdentity();
        Gum_LookAt(D_001BD488, D_001BD498, D_001BD4A8);
        func_07DA98((int)(obj + 0x8C), 2, 0, 0);
        memset(&v, 0, 12);
        v.x = *(float *)(obj + 0xA4);
        v.y = v.x;
        v.z = v.x;
        t = v;
        Gum_Scale(&t);
        if (values != 0)
            func_096828(values);
        D_001A5884 = *(int *)(obj + 0xA0);
        func_076988(mat, ((Info *)*(char **)(obj + 0xAC))->f4, 0, 0xFFFF, 1, 0, 0);
        Gum_MatrixMode(1);
        Gum_PopMatrix();
        Gum_UpdateMatrix();
        Gum_MatrixMode(2);
        Gum_PopMatrix();
        Gum_UpdateMatrix();
        if (values != 0)
            func_0967A8();
    } else {
        func_0A21D8(obj, values, 0, 0);
    }
}

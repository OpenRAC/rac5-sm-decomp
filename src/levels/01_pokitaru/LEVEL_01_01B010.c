/* RAC5 role
 * Symbol: func_01B010
 * Name: RenderView
 * Kind: descriptive
 * Subsystem: Graphics / Frame
 * Confidence: high
 * Behavior: Draws one view of the level. It selects the view, culls the
 *   objects and sorts the draw layers. Then it draws in a fixed order the
 *   static objects, the shrubs, the queued mesh parts in two passes, a shadow
 *   pass over the shrubs near the player, and the screen effects, and between
 *   them it runs the queued callbacks of ranges of layers. Several switches
 *   leave single passes out.
 * Evidence: The camera, fog and layer functions get the number of the view.
 *   func_07DD38 culls the objects, func_083E38 draws the static objects,
 *   func_082DA8 the shrubs, func_090568 the queued mesh parts and func_09A5C0
 *   runs the callbacks of a range of layers. LEVEL_01:0x01B388 calls it for
 *   every active view.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x01B010; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x01B010 */
typedef struct {
    float x, y, z;
} Vec3;
typedef struct {
    unsigned char pad00[0x30];
    float x, y, z;
    unsigned char pad3C[0x59C - 0x3C];
    void *p59C;
} Actor;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Sphere;

extern Actor D_00235140;
extern int D_001EF418;
extern int D_001EF424;
extern unsigned char D_001EF40A;
extern unsigned char D_001EF40B;
extern unsigned char D_001EF40C;
extern unsigned char D_001EF40D;
extern unsigned char D_001EF409;
extern unsigned char D_001F63D8;
extern int D_001F63DC;
extern char D_0023A670[];
extern void FOG_Update(unsigned int) __asm__("FOG_Update__FUi");

extern void func_08F370(int);
extern void func_07DD38(int);
extern void func_001000(int);
extern void func_0979E8(int, int, int, int);
extern void func_099628(int);
extern int func_0182B0(void);
extern void func_093EA8(int);
extern void func_0949D0(void);
extern void func_09A568(int);
extern void func_09A5C0(int, int, int);
extern void func_0A2110(int, int);
extern void func_017F68(void);
extern char *func_0011C8(void);
extern void func_083E38(char *, int);
extern void func_082DA8(char *, int, Sphere, int);
extern void func_07F010(void);
extern void func_090568(int, int);
extern void func_084268(void);
extern void func_09FAB0(void);
extern void func_0359F0(void);
extern void func_07ED68(void);
extern void func_0180B8(void);
extern void func_07F080(void);
extern void func_035A10(void);
extern void func_035988(void);
extern void func_0913D0(void);
extern void func_08F468(char *, int);
extern void func_0A2558(int);
extern void func_080130(Vec3 *, float);
extern void func_094D28(int, float);
extern void func_07E4C8(int);
extern void func_0B00D0(void);

void func_01B010(int frame)
{
    Actor *player;
    Sphere v;
    Vec3 tmp;
    char *p;

    D_001EF418 = frame;
    func_08F370(frame & 0xFF);
    if (D_001EF40D) {
        func_07DD38(1);
        func_001000(frame);
        func_0979E8(0, 0x1D, frame, 0);
        func_099628(frame);
    }
    D_001EF424 = func_0182B0();
    D_001F63D8 = 0;
    func_093EA8(D_001F63DC);
    if (D_001EF40C)
        func_0949D0();
    FOG_Update(frame);
    func_09A568(D_001EF418);
    func_09A5C0(0, 1, frame);
    func_0A2110(1, 2);
    func_017F68();
    func_09A5C0(2, 3, frame);
    if (D_001EF409) {
        p = func_0011C8();
        func_083E38(p + 0x30, D_001EF424);
    }
    func_09A5C0(4, 5, frame);
    player = &D_00235140;
    if (player != 0) {
        v.x = player->x;
        v.y = player->y;
        v.z = player->z;
        v.w = 4.0f;
        p = func_0011C8();
        func_082DA8(p + 0x30, D_001EF424, v, 0);
    }
    func_09A5C0(6, 7, frame);
    func_07F010();
    func_001000(frame);
    if (D_001EF40A)
        func_090568(0, 1);
    func_084268();
    func_09FAB0();
    func_0359F0();
    if (D_001EF40C)
        func_07ED68();
    func_09A5C0(8, 9, frame);
    if (D_001EF40B)
        func_0180B8();
    func_07F080();
    if (D_001EF40A)
        func_090568(2, 3);
    p = func_0011C8();
    func_082DA8(p + 0x30, D_001EF424, v, 1);
    func_035A10();
    func_035988();
    if (D_001EF40C)
        func_07ED68();
    if (D_001EF40A)
        func_0913D0();
    func_08F468(D_0023A670, frame & 0xFF);
    func_0A2558(0);
    if (D_001EF40C) {
        if (player->p59C != 0) {
            p = func_0011C8();
            tmp = *(Vec3 *)(p + 0x30);
            func_080130(&tmp, 36.0f);
        }
    }
    func_09A5C0(0xA, 0xB, frame);
    func_094D28(frame, 0.033333335f);
    func_09A5C0(0xD, 0xE, frame);
    func_09A5C0(0xF, 0x13, frame);
    func_09A5C0(0x14, 0x17, frame);
    func_09A5C0(0x18, 0x1B, frame);
    func_07E4C8(4);
    func_09A5C0(0x1C, 0x1D, frame);
    func_0A2110(0, 2);
    func_0B00D0();
}

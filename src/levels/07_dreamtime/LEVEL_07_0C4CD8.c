/* RAC5 role
 * Symbol: func_0C4CD8
 * Name: UpdateLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: medium
 * Behavior: Runs one frame of a selection menu unless a global byte disables
 *   it. It draws or prepares the menu, reads the pad, then either closes the
 *   menu, refuses with a sound, confirms the selected level or passes the
 *   buttons to the list handler. Finally it advances the pulse object and
 *   moves a counter and the shown index toward the current selection.
 * Evidence: func_0BC468 returns the selected list entry, func_0B8080 plays a
 *   sound by index, func_028D10 stores the chosen number in D_002082CC and
 *   func_01AF68 receives it. The purpose of func_0C43F8 and the meaning of the
 *   numbers 6 and 0x17 are not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0C4CD8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0C4CD8 */
typedef struct { char pad0[0xD0]; int wD0; } Sel;
extern unsigned char D_00213300;
extern int D_002132F8;
extern int D_0022F4F0;
extern int D_002082CC;
extern int D_00213268;
extern int D_0021326C;
extern int D_00213270;
extern int D_00213284;
extern char D_0033E980[];
extern char D_00210D30[];
extern void func_0C43F8(void);
extern int func_0BC468(void *list);
extern unsigned int func_08A0F0(int value);
extern int func_0B8080(int index);
extern int func_028CC0(void);
extern int func_0BEB80(void);
extern unsigned char func_0279E0(unsigned int index);
extern void func_028D10(unsigned int value);
extern int func_028CE8(void);
extern int func_01AF68(int a0, int a1);
extern void func_01AEE8(int state, int arg);
extern int func_0BB708(void *o, int arg);
extern void func_0B4A80(void *cursor);

static __inline__ int Ready(void)
{
    return D_002132F8 >= 10;
}

void func_0C4CD8(void)
{
    Sel *s0;
    int btn;
    int a;
    int sel;

    if (D_00213300) return;
    func_0C43F8();
    s0 = (Sel *)func_0BC468(D_0033E980);
    btn = func_08A0F0(1);
    if (btn & 8) {
        if (Ready()) {
            func_0B8080(0);
            func_028CC0();
            func_01AEE8(4, 0);
        }
    } else if (btn & 0x1000) {
        if (Ready()) {
            func_0B8080(0);
refuse:
            func_0B8080(7);
            if (!func_0BEB80()) {
                func_028CC0();
                func_01AEE8(4, 0);
            }
        }
    } else if (btn & 0x4000) {
        if (s0) {
            func_0B8080(1);
            a = s0->wD0;
            if (a == D_0022F4F0) goto refuse;
            if (a == 6) {
                if (D_0022F4F0 == 0x17) goto refuse;
                if (func_0279E0(0x17)) func_028D10(0x17);
                else func_028D10(s0->wD0);
            } else {
                func_028D10(a);
            }
            if (!func_028CE8()) func_01AF68(D_002082CC, 1);
            else func_01AEE8(4, 0);
        }
    } else {
        func_0BB708(D_0033E980, btn);
    }
    func_0B4A80(D_00210D30);
    if (s0) {
        if (s0->wD0) {
            sel = s0->wD0 - 1;
            D_00213284 = sel;
            if (D_00213268 != sel) {
                if (D_0021326C == 1) D_00213268 = sel;
                else D_0021326C = D_0021326C - 1;
            } else {
                if (D_0021326C < D_00213270) D_0021326C = D_0021326C + 1;
            }
        }
    }
}

/* RAC5 role
 * Symbol: func_0D46A0
 * Name: UpdateItemGridInput
 * Kind: descriptive
 * Subsystem: Menu / Item grid
 * Confidence: high
 * Behavior: Reads the pressed buttons and the item under the cursor, then
 *   handles one action: leave the screen, open another screen, toggle the
 *   confirmation flag, or select an unlocked item and remember its cell. While
 *   the confirmation flag is clear, the four direction buttons move the cursor
 *   with wrap-around, taking into account that rows from 2 upward have three
 *   columns. It finishes by correcting the column, updating the two cursor
 *   objects and refreshing the selected cell.
 * Evidence: The grid D_0020D968 holds five columns per row and is indexed
 *   with the row and column globals, which func_0D5628 and the routine at
 *   0x0D40E0 use the same way. func_024830 and func_024858 decide whether an
 *   item can be used, and func_0B71F8 is called with a different index for
 *   each action. The routine at LEVEL_01 0x0D3260 is the same routine. The
 *   names of the screens opened by func_0BDDD0 are not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0D46A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0D46A0 */
struct Obj {
    int pad[2];
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    unsigned char f1c;
    unsigned char pad1[3];
    int f20;
    int f24;
};

extern int D_0020D968[][5];
extern int D_0020D9A4;
extern int D_0020D9A8;
extern int D_0020D9AC;
extern int D_0020D9B0;
extern unsigned char D_0020D9B8;
extern int D_0020D9BC;
extern int D_0020D9C0;
extern struct Obj D_0020D9F0;
extern struct Obj D_0020D9C8;
extern int D_00205A08;

extern unsigned int func_088388(int value);
extern int func_0B71F8(int index);
extern void func_019EA8(int a0, int a1);
extern int func_0BDDD0(int a0);
extern void func_0CC780(unsigned int value);
extern int func_024830(int category, int selector);
extern int func_024858(int x, int y);
extern void func_0B3DB8(int *p);
extern void func_0D45E0(void);
extern void func_0B3BF8(struct Obj *obj);
extern void func_0D5628(void *s);

static __inline__ int Pressed(unsigned int in, unsigned int mask)
{
    return in & mask;
}

static __inline__ void ResetPast(int *v, int max)
{
    if (max < *v)
        *v = 0;
}

static __inline__ void Wrap(int *v, int max)
{
    if (*v < 0) {
        int over = -*v;

        *v = max - over;
    } else if (max < *v) {
        *v = *v - max;
    }
}

void func_0D46A0(void)
{
    unsigned int in;
    int item;

    in = func_088388(0x6B10);
    item = D_0020D968[D_0020D9A8][D_0020D9A4];
    if (Pressed(in, 0x8)) {
        func_0B71F8(7);
        func_019EA8(4, 0);
    } else if (Pressed(in, 0x1000)) {
        func_0B71F8(0);
        func_0B71F8(7);
        func_0BDDD0(3);
    } else if (Pressed(in, 0x2000)) {
        func_0CC780(4);
        func_0BDDD0(10);
    } else if (Pressed(in, 0x8000)) {
        if (item != 0 && func_024830(item, -1) && !func_024858(item, -1)) {
            D_0020D9B8 ^= 1;
            func_0B71F8(1);
        }
    } else if (Pressed(in, 0x4000)) {
        if (item != 0 && func_024830(item, -1) && !func_024858(item, -1)) {
            D_00205A08 = item;
            D_0020D9AC = D_0020D9A4;
            D_0020D9B0 = D_0020D9A8;
            func_0B71F8(1);
            func_0B3DB8((int *)&D_0020D9F0);
        }
    } else if (D_0020D9B8 == 0) {
        if (Pressed(in, 0x10)) {
            func_0B71F8(8);
            D_0020D9A8 = D_0020D9A8 - 1;
            if (D_0020D9A8 < 0)
                D_0020D9A8 = D_0020D9C0;
            func_0D45E0();
            func_0B3DB8((int *)&D_0020D9C8);
        } else if (Pressed(in, 0x40)) {
            func_0B71F8(8);
            D_0020D9A8 = D_0020D9A8 + 1;
            if (3 <= D_0020D9A4) {
                if (1 < D_0020D9A8) {
                    D_0020D9A8 = 2;
                    D_0020D9A4 = 2;
                }
            } else {
                if (D_0020D9C0 < D_0020D9A8)
                    D_0020D9A8 = 0;
            }
            func_0D45E0();
            func_0B3DB8((int *)&D_0020D9C8);
        } else if (Pressed(in, 0x80)) {
            func_0B71F8(8);
            D_0020D9A4 = D_0020D9A4 - 1;
            if (D_0020D9A4 < 0)
                D_0020D9A4 = D_0020D9BC;
            func_0D45E0();
            func_0B3DB8((int *)&D_0020D9C8);
        } else if (Pressed(in, 0x20)) {
            func_0B71F8(8);
            D_0020D9A4 = D_0020D9A4 + 1;
            if (D_0020D9A8 == D_0020D9C0)
                ResetPast(&D_0020D9A4, 2);
            else
                ResetPast(&D_0020D9A4, D_0020D9BC);
            func_0D45E0();
            func_0B3DB8((int *)&D_0020D9C8);
        }
    }
    if (1 < D_0020D9A8)
        Wrap(&D_0020D9A4, 2);
    func_0B3BF8(&D_0020D9C8);
    func_0B3BF8(&D_0020D9F0);
    func_0D5628(0);
}

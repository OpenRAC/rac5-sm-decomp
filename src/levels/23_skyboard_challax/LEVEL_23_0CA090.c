/* RAC5 role
 * Symbol: func_0CA090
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
 * Evidence: The grid D_001D7D68 holds five columns per row and is indexed
 *   with the row and column globals, which func_0CB018 and the routine at
 *   0x0D40E0 use the same way. func_022F68 and func_022F90 decide whether an
 *   item can be used, and func_0ACDE8 is called with a different index for
 *   each action. The routine at LEVEL_01 0x0D3260 is the same routine. The
 *   names of the screens opened by func_0B3820 are not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0CA090; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0CA090 */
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

extern int D_001D7D68[][5];
extern int D_001D7DA4;
extern int D_001D7DA8;
extern int D_001D7DAC;
extern int D_001D7DB0;
extern unsigned char D_001D7DB8;
extern int D_001D7DBC;
extern int D_001D7DC0;
extern struct Obj D_001D7DF0;
extern struct Obj D_001D7DC8;
extern int D_001CFE08;

extern unsigned int func_07DEE0(int value);
extern int func_0ACDE8(int index);
extern void func_019338(int a0, int a1);
extern int func_0B3820(int a0);
extern void func_0C2178(unsigned int value);
extern int func_022F68(int category, int selector);
extern int func_022F90(int x, int y);
extern void func_0A99C0(int *p);
extern void func_0C9FD0(void);
extern void func_0A9800(struct Obj *obj);
extern void func_0CB018(void *s);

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

void func_0CA090(void)
{
    unsigned int in;
    int item;

    in = func_07DEE0(0x6B10);
    item = D_001D7D68[D_001D7DA8][D_001D7DA4];
    if (Pressed(in, 0x8)) {
        func_0ACDE8(7);
        func_019338(4, 0);
    } else if (Pressed(in, 0x1000)) {
        func_0ACDE8(0);
        func_0ACDE8(7);
        func_0B3820(3);
    } else if (Pressed(in, 0x2000)) {
        func_0C2178(4);
        func_0B3820(10);
    } else if (Pressed(in, 0x8000)) {
        if (item != 0 && func_022F68(item, -1) && !func_022F90(item, -1)) {
            D_001D7DB8 ^= 1;
            func_0ACDE8(1);
        }
    } else if (Pressed(in, 0x4000)) {
        if (item != 0 && func_022F68(item, -1) && !func_022F90(item, -1)) {
            D_001CFE08 = item;
            D_001D7DAC = D_001D7DA4;
            D_001D7DB0 = D_001D7DA8;
            func_0ACDE8(1);
            func_0A99C0((int *)&D_001D7DF0);
        }
    } else if (D_001D7DB8 == 0) {
        if (Pressed(in, 0x10)) {
            func_0ACDE8(8);
            D_001D7DA8 = D_001D7DA8 - 1;
            if (D_001D7DA8 < 0)
                D_001D7DA8 = D_001D7DC0;
            func_0C9FD0();
            func_0A99C0((int *)&D_001D7DC8);
        } else if (Pressed(in, 0x40)) {
            func_0ACDE8(8);
            D_001D7DA8 = D_001D7DA8 + 1;
            if (3 <= D_001D7DA4) {
                if (1 < D_001D7DA8) {
                    D_001D7DA8 = 2;
                    D_001D7DA4 = 2;
                }
            } else {
                if (D_001D7DC0 < D_001D7DA8)
                    D_001D7DA8 = 0;
            }
            func_0C9FD0();
            func_0A99C0((int *)&D_001D7DC8);
        } else if (Pressed(in, 0x80)) {
            func_0ACDE8(8);
            D_001D7DA4 = D_001D7DA4 - 1;
            if (D_001D7DA4 < 0)
                D_001D7DA4 = D_001D7DBC;
            func_0C9FD0();
            func_0A99C0((int *)&D_001D7DC8);
        } else if (Pressed(in, 0x20)) {
            func_0ACDE8(8);
            D_001D7DA4 = D_001D7DA4 + 1;
            if (D_001D7DA8 == D_001D7DC0)
                ResetPast(&D_001D7DA4, 2);
            else
                ResetPast(&D_001D7DA4, D_001D7DBC);
            func_0C9FD0();
            func_0A99C0((int *)&D_001D7DC8);
        }
    }
    if (1 < D_001D7DA8)
        Wrap(&D_001D7DA4, 2);
    func_0A9800(&D_001D7DC8);
    func_0A9800(&D_001D7DF0);
    func_0CB018(0);
}

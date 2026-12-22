/* RAC5 role
 * Symbol: func_0C2958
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
 * Evidence: The grid D_001B2818 holds five columns per row and is indexed
 *   with the row and column globals, which func_0C38E0 and the routine at
 *   0x0D40E0 use the same way. func_022890 and func_0228B8 decide whether an
 *   item can be used, and func_0A50B0 is called with a different index for
 *   each action. The routine at LEVEL_01 0x0D3260 is the same routine. The
 *   names of the screens opened by func_0ABF08 are not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0C2958; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0C2958 */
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

extern int D_001B2818[][5];
extern int D_001B2854;
extern int D_001B2858;
extern int D_001B285C;
extern int D_001B2860;
extern unsigned char D_001B2868;
extern int D_001B286C;
extern int D_001B2870;
extern struct Obj D_001B28A0;
extern struct Obj D_001B2878;
extern int D_001AAA88;

extern unsigned int func_0795B8(int value);
extern int func_0A50B0(int index);
extern void func_018B98(int a0, int a1);
extern int func_0ABF08(int a0);
extern void func_0BAA40(unsigned int value);
extern int func_022890(int category, int selector);
extern int func_0228B8(int x, int y);
extern void func_0A1548(int *p);
extern void func_0C2898(void);
extern void func_0A1388(struct Obj *obj);
extern void func_0C38E0(void *s);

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

void func_0C2958(void)
{
    unsigned int in;
    int item;

    in = func_0795B8(0x6B10);
    item = D_001B2818[D_001B2858][D_001B2854];
    if (Pressed(in, 0x8)) {
        func_0A50B0(7);
        func_018B98(4, 0);
    } else if (Pressed(in, 0x1000)) {
        func_0A50B0(0);
        func_0A50B0(7);
        func_0ABF08(3);
    } else if (Pressed(in, 0x2000)) {
        func_0BAA40(4);
        func_0ABF08(10);
    } else if (Pressed(in, 0x8000)) {
        if (item != 0 && func_022890(item, -1) && !func_0228B8(item, -1)) {
            D_001B2868 ^= 1;
            func_0A50B0(1);
        }
    } else if (Pressed(in, 0x4000)) {
        if (item != 0 && func_022890(item, -1) && !func_0228B8(item, -1)) {
            D_001AAA88 = item;
            D_001B285C = D_001B2854;
            D_001B2860 = D_001B2858;
            func_0A50B0(1);
            func_0A1548((int *)&D_001B28A0);
        }
    } else if (D_001B2868 == 0) {
        if (Pressed(in, 0x10)) {
            func_0A50B0(8);
            D_001B2858 = D_001B2858 - 1;
            if (D_001B2858 < 0)
                D_001B2858 = D_001B2870;
            func_0C2898();
            func_0A1548((int *)&D_001B2878);
        } else if (Pressed(in, 0x40)) {
            func_0A50B0(8);
            D_001B2858 = D_001B2858 + 1;
            if (3 <= D_001B2854) {
                if (1 < D_001B2858) {
                    D_001B2858 = 2;
                    D_001B2854 = 2;
                }
            } else {
                if (D_001B2870 < D_001B2858)
                    D_001B2858 = 0;
            }
            func_0C2898();
            func_0A1548((int *)&D_001B2878);
        } else if (Pressed(in, 0x80)) {
            func_0A50B0(8);
            D_001B2854 = D_001B2854 - 1;
            if (D_001B2854 < 0)
                D_001B2854 = D_001B286C;
            func_0C2898();
            func_0A1548((int *)&D_001B2878);
        } else if (Pressed(in, 0x20)) {
            func_0A50B0(8);
            D_001B2854 = D_001B2854 + 1;
            if (D_001B2858 == D_001B2870)
                ResetPast(&D_001B2854, 2);
            else
                ResetPast(&D_001B2854, D_001B286C);
            func_0C2898();
            func_0A1548((int *)&D_001B2878);
        }
    }
    if (1 < D_001B2858)
        Wrap(&D_001B2854, 2);
    func_0A1388(&D_001B2878);
    func_0A1388(&D_001B28A0);
    func_0C38E0(0);
}

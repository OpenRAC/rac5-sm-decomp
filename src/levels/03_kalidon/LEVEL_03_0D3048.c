/* RAC5 role
 * Symbol: func_0D3048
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
 * Evidence: The grid D_0021CFE8 holds five columns per row and is indexed
 *   with the row and column globals, which func_0D3FD0 and the routine at
 *   0x0D40E0 use the same way. func_024D98 and func_024DC0 decide whether an
 *   item can be used, and func_0B5E08 is called with a different index for
 *   each action. The routine at LEVEL_01 0x0D3260 is the same routine. The
 *   names of the screens opened by func_0BC868 are not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0D3048; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0D3048 */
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

extern int D_0021CFE8[][5];
extern int D_0021D024;
extern int D_0021D028;
extern int D_0021D02C;
extern int D_0021D030;
extern unsigned char D_0021D038;
extern int D_0021D03C;
extern int D_0021D040;
extern struct Obj D_0021D070;
extern struct Obj D_0021D048;
extern int D_00215088;

extern unsigned int func_087E78(int value);
extern int func_0B5E08(int index);
extern void func_01A590(int a0, int a1);
extern int func_0BC868(int a0);
extern void func_0CB128(unsigned int value);
extern int func_024D98(int category, int selector);
extern int func_024DC0(int x, int y);
extern void func_0B29C8(int *p);
extern void func_0D2F88(void);
extern void func_0B2808(struct Obj *obj);
extern void func_0D3FD0(void *s);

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

void func_0D3048(void)
{
    unsigned int in;
    int item;

    in = func_087E78(0x6B10);
    item = D_0021CFE8[D_0021D028][D_0021D024];
    if (Pressed(in, 0x8)) {
        func_0B5E08(7);
        func_01A590(4, 0);
    } else if (Pressed(in, 0x1000)) {
        func_0B5E08(0);
        func_0B5E08(7);
        func_0BC868(3);
    } else if (Pressed(in, 0x2000)) {
        func_0CB128(4);
        func_0BC868(10);
    } else if (Pressed(in, 0x8000)) {
        if (item != 0 && func_024D98(item, -1) && !func_024DC0(item, -1)) {
            D_0021D038 ^= 1;
            func_0B5E08(1);
        }
    } else if (Pressed(in, 0x4000)) {
        if (item != 0 && func_024D98(item, -1) && !func_024DC0(item, -1)) {
            D_00215088 = item;
            D_0021D02C = D_0021D024;
            D_0021D030 = D_0021D028;
            func_0B5E08(1);
            func_0B29C8((int *)&D_0021D070);
        }
    } else if (D_0021D038 == 0) {
        if (Pressed(in, 0x10)) {
            func_0B5E08(8);
            D_0021D028 = D_0021D028 - 1;
            if (D_0021D028 < 0)
                D_0021D028 = D_0021D040;
            func_0D2F88();
            func_0B29C8((int *)&D_0021D048);
        } else if (Pressed(in, 0x40)) {
            func_0B5E08(8);
            D_0021D028 = D_0021D028 + 1;
            if (3 <= D_0021D024) {
                if (1 < D_0021D028) {
                    D_0021D028 = 2;
                    D_0021D024 = 2;
                }
            } else {
                if (D_0021D040 < D_0021D028)
                    D_0021D028 = 0;
            }
            func_0D2F88();
            func_0B29C8((int *)&D_0021D048);
        } else if (Pressed(in, 0x80)) {
            func_0B5E08(8);
            D_0021D024 = D_0021D024 - 1;
            if (D_0021D024 < 0)
                D_0021D024 = D_0021D03C;
            func_0D2F88();
            func_0B29C8((int *)&D_0021D048);
        } else if (Pressed(in, 0x20)) {
            func_0B5E08(8);
            D_0021D024 = D_0021D024 + 1;
            if (D_0021D028 == D_0021D040)
                ResetPast(&D_0021D024, 2);
            else
                ResetPast(&D_0021D024, D_0021D03C);
            func_0D2F88();
            func_0B29C8((int *)&D_0021D048);
        }
    }
    if (1 < D_0021D028)
        Wrap(&D_0021D024, 2);
    func_0B2808(&D_0021D048);
    func_0B2808(&D_0021D070);
    func_0D3FD0(0);
}

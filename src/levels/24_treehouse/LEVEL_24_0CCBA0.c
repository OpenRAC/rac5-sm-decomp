/* RAC5 role
 * Symbol: func_0CCBA0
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
 * Evidence: The grid D_001D55E8 holds five columns per row and is indexed
 *   with the row and column globals, which func_0CDB28 and the routine at
 *   0x0D40E0 use the same way. func_022CA0 and func_022CC8 decide whether an
 *   item can be used, and func_0AF8B0 is called with a different index for
 *   each action. The routine at LEVEL_01 0x0D3260 is the same routine. The
 *   names of the screens opened by func_0B6348 are not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0CCBA0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0CCBA0 */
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

extern int D_001D55E8[][5];
extern int D_001D5624;
extern int D_001D5628;
extern int D_001D562C;
extern int D_001D5630;
extern unsigned char D_001D5638;
extern int D_001D563C;
extern int D_001D5640;
extern struct Obj D_001D5670;
extern struct Obj D_001D5648;
extern int D_001CD688;

extern unsigned int func_0812C0(int value);
extern int func_0AF8B0(int index);
extern void func_018E18(int a0, int a1);
extern int func_0B6348(int a0);
extern void func_0C4C88(unsigned int value);
extern int func_022CA0(int category, int selector);
extern int func_022CC8(int x, int y);
extern void func_0AC458(int *p);
extern void func_0CCAE0(void);
extern void func_0AC298(struct Obj *obj);
extern void func_0CDB28(void *s);

static __inline__ int Pressed(unsigned int in, unsigned int mask)
{
    return (in & mask) != 0;
}

static __inline__ int HasItem(int item)
{
    return item != 0;
}

static __inline__ int IsUnlocked(int item)
{
    return func_022CA0(item, -1) != 0;
}

static __inline__ int IsBlocked(int item)
{
    return func_022CC8(item, -1) != 0;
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

void func_0CCBA0(void)
{
    unsigned int in;
    int item;

    in = func_0812C0(0x6B10);
    item = D_001D55E8[D_001D5628][D_001D5624];
    if (Pressed(in, 0x8)) {
        func_0AF8B0(7);
        func_018E18(4, 0);
    } else if (Pressed(in, 0x1000)) {
        func_0AF8B0(0);
        func_0AF8B0(7);
        func_0B6348(3);
    } else if (Pressed(in, 0x2000)) {
        func_0C4C88(4);
        func_0B6348(10);
    } else if (Pressed(in, 0x8000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_001D5638 ^= 1;
            func_0AF8B0(1);
        }
    } else if (Pressed(in, 0x4000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_001CD688 = item;
            D_001D562C = D_001D5624;
            D_001D5630 = D_001D5628;
            func_0AF8B0(1);
            func_0AC458((int *)&D_001D5670);
        }
    } else if (D_001D5638 == 0) {
        if (Pressed(in, 0x10)) {
            func_0AF8B0(8);
            D_001D5628 = D_001D5628 - 1;
            if (D_001D5628 < 0)
                D_001D5628 = D_001D5640;
            func_0CCAE0();
            func_0AC458((int *)&D_001D5648);
        } else if (Pressed(in, 0x40)) {
            func_0AF8B0(8);
            D_001D5628 = D_001D5628 + 1;
            if (3 <= D_001D5624) {
                if (1 < D_001D5628) {
                    D_001D5628 = 2;
                    D_001D5624 = 2;
                }
            } else {
                if (D_001D5640 < D_001D5628)
                    D_001D5628 = 0;
            }
            func_0CCAE0();
            func_0AC458((int *)&D_001D5648);
        } else if (Pressed(in, 0x80)) {
            func_0AF8B0(8);
            D_001D5624 = D_001D5624 - 1;
            if (D_001D5624 < 0)
                D_001D5624 = D_001D563C;
            func_0CCAE0();
            func_0AC458((int *)&D_001D5648);
        } else if (Pressed(in, 0x20)) {
            func_0AF8B0(8);
            D_001D5624 = D_001D5624 + 1;
            if (D_001D5628 == D_001D5640)
                ResetPast(&D_001D5624, 2);
            else
                ResetPast(&D_001D5624, D_001D563C);
            func_0CCAE0();
            func_0AC458((int *)&D_001D5648);
        }
    }
    if (1 < D_001D5628)
        Wrap(&D_001D5624, 2);
    func_0AC298(&D_001D5648);
    func_0AC298(&D_001D5670);
    func_0CDB28(0);
}

/* RAC5 role
 * Symbol: func_0D52C0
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
 * Evidence: The grid D_00218C68 holds five columns per row and is indexed
 *   with the row and column globals, which func_0D6248 reads the same way.
 *   func_025490 and func_0254B8 decide whether an item can be used, and
 *   func_0B8080 is called with a different index for each action. The names of
 *   the screens opened by func_0BEAE0 are not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0D52C0; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0D52C0 */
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

extern int D_00218C68[][5];
extern int D_00218CA4;
extern int D_00218CA8;
extern int D_00218CAC;
extern int D_00218CB0;
extern unsigned char D_00218CB8;
extern int D_00218CBC;
extern int D_00218CC0;
extern struct Obj D_00218CF0;
extern struct Obj D_00218CC8;
extern int D_00210D08;

extern unsigned int func_08A0F0(int value);
extern int func_0B8080(int index);
extern void func_01AEE8(int a0, int a1);
extern int func_0BEAE0(int a0);
extern void func_0CD3A0(unsigned int value);
extern int func_025490(int category, int selector);
extern int func_0254B8(int x, int y);
extern void func_0B4C40(int *p);
extern void func_0D5200(void);
extern void func_0B4A80(struct Obj *obj);
extern void func_0D6248(void *s);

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
    return func_025490(item, -1) != 0;
}

static __inline__ int IsBlocked(int item)
{
    return func_0254B8(item, -1) != 0;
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

void func_0D52C0(void)
{
    unsigned int in;
    int item;

    in = func_08A0F0(0x6B10);
    item = D_00218C68[D_00218CA8][D_00218CA4];
    if (Pressed(in, 0x8)) {
        func_0B8080(7);
        func_01AEE8(4, 0);
    } else if (Pressed(in, 0x1000)) {
        func_0B8080(0);
        func_0B8080(7);
        func_0BEAE0(3);
    } else if (Pressed(in, 0x2000)) {
        func_0CD3A0(4);
        func_0BEAE0(10);
    } else if (Pressed(in, 0x8000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_00218CB8 ^= 1;
            func_0B8080(1);
        }
    } else if (Pressed(in, 0x4000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_00210D08 = item;
            D_00218CAC = D_00218CA4;
            D_00218CB0 = D_00218CA8;
            func_0B8080(1);
            func_0B4C40((int *)&D_00218CF0);
        }
    } else if (D_00218CB8 == 0) {
        if (Pressed(in, 0x10)) {
            func_0B8080(8);
            D_00218CA8 = D_00218CA8 - 1;
            if (D_00218CA8 < 0)
                D_00218CA8 = D_00218CC0;
            func_0D5200();
            func_0B4C40((int *)&D_00218CC8);
        } else if (Pressed(in, 0x40)) {
            func_0B8080(8);
            D_00218CA8 = D_00218CA8 + 1;
            if (3 <= D_00218CA4) {
                if (1 < D_00218CA8) {
                    D_00218CA8 = 2;
                    D_00218CA4 = 2;
                }
            } else {
                if (D_00218CC0 < D_00218CA8)
                    D_00218CA8 = 0;
            }
            func_0D5200();
            func_0B4C40((int *)&D_00218CC8);
        } else if (Pressed(in, 0x80)) {
            func_0B8080(8);
            D_00218CA4 = D_00218CA4 - 1;
            if (D_00218CA4 < 0)
                D_00218CA4 = D_00218CBC;
            func_0D5200();
            func_0B4C40((int *)&D_00218CC8);
        } else if (Pressed(in, 0x20)) {
            func_0B8080(8);
            D_00218CA4 = D_00218CA4 + 1;
            if (D_00218CA8 == D_00218CC0)
                ResetPast(&D_00218CA4, 2);
            else
                ResetPast(&D_00218CA4, D_00218CBC);
            func_0D5200();
            func_0B4C40((int *)&D_00218CC8);
        }
    }
    if (1 < D_00218CA8)
        Wrap(&D_00218CA4, 2);
    func_0B4A80(&D_00218CC8);
    func_0B4A80(&D_00218CF0);
    func_0D6248(0);
}

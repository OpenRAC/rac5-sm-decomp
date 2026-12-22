/* RAC5 role
 * Symbol: func_0DE208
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
 * Evidence: The grid D_0024D828 holds five columns per row and is indexed
 *   with the row and column globals, which func_0DF190 reads the same way.
 *   func_025748 and func_025770 decide whether an item can be used, and
 *   func_0C0F10 is called with a different index for each action. The names of
 *   the screens opened by func_0C79A8 are not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0DE208; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0DE208 */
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

extern int D_0024D828[][5];
extern int D_0024D864;
extern int D_0024D868;
extern int D_0024D86C;
extern int D_0024D870;
extern unsigned char D_0024D878;
extern int D_0024D87C;
extern int D_0024D880;
extern struct Obj D_0024D8B0;
extern struct Obj D_0024D888;
extern int D_002458C8;

extern unsigned int func_090070(int value);
extern int func_0C0F10(int index);
extern void func_01B1A0(int a0, int a1);
extern int func_0C79A8(int a0);
extern void func_0D62E8(unsigned int value);
extern int func_025748(int category, int selector);
extern int func_025770(int x, int y);
extern void func_0BD878(int *p);
extern void func_0DE148(void);
extern void func_0BD6B8(struct Obj *obj);
extern void func_0DF190(void *s);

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
    return func_025748(item, -1) != 0;
}

static __inline__ int IsBlocked(int item)
{
    return func_025770(item, -1) != 0;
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

void func_0DE208(void)
{
    unsigned int in;
    int item;

    in = func_090070(0x6B10);
    item = D_0024D828[D_0024D868][D_0024D864];
    if (Pressed(in, 0x8)) {
        func_0C0F10(7);
        func_01B1A0(4, 0);
    } else if (Pressed(in, 0x1000)) {
        func_0C0F10(0);
        func_0C0F10(7);
        func_0C79A8(3);
    } else if (Pressed(in, 0x2000)) {
        func_0D62E8(4);
        func_0C79A8(10);
    } else if (Pressed(in, 0x8000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_0024D878 ^= 1;
            func_0C0F10(1);
        }
    } else if (Pressed(in, 0x4000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_002458C8 = item;
            D_0024D86C = D_0024D864;
            D_0024D870 = D_0024D868;
            func_0C0F10(1);
            func_0BD878((int *)&D_0024D8B0);
        }
    } else if (D_0024D878 == 0) {
        if (Pressed(in, 0x10)) {
            func_0C0F10(8);
            D_0024D868 = D_0024D868 - 1;
            if (D_0024D868 < 0)
                D_0024D868 = D_0024D880;
            func_0DE148();
            func_0BD878((int *)&D_0024D888);
        } else if (Pressed(in, 0x40)) {
            func_0C0F10(8);
            D_0024D868 = D_0024D868 + 1;
            if (3 <= D_0024D864) {
                if (1 < D_0024D868) {
                    D_0024D868 = 2;
                    D_0024D864 = 2;
                }
            } else {
                if (D_0024D880 < D_0024D868)
                    D_0024D868 = 0;
            }
            func_0DE148();
            func_0BD878((int *)&D_0024D888);
        } else if (Pressed(in, 0x80)) {
            func_0C0F10(8);
            D_0024D864 = D_0024D864 - 1;
            if (D_0024D864 < 0)
                D_0024D864 = D_0024D87C;
            func_0DE148();
            func_0BD878((int *)&D_0024D888);
        } else if (Pressed(in, 0x20)) {
            func_0C0F10(8);
            D_0024D864 = D_0024D864 + 1;
            if (D_0024D868 == D_0024D880)
                ResetPast(&D_0024D864, 2);
            else
                ResetPast(&D_0024D864, D_0024D87C);
            func_0DE148();
            func_0BD878((int *)&D_0024D888);
        }
    }
    if (1 < D_0024D868)
        Wrap(&D_0024D864, 2);
    func_0BD6B8(&D_0024D888);
    func_0BD6B8(&D_0024D8B0);
    func_0DF190(0);
}

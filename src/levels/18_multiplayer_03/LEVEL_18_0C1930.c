/* RAC5 role
 * Symbol: func_0C1930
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
 * Evidence: The grid D_001B3C98 holds five columns per row and is indexed
 *   with the row and column globals, which func_0C28B8 reads the same way.
 *   func_021ED8 and func_021F00 decide whether an item can be used, and
 *   func_0A40A8 is called with a different index for each action. The names of
 *   the screens opened by func_0AAEE0 are not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0C1930; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0C1930 */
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

extern int D_001B3C98[][5];
extern int D_001B3CD4;
extern int D_001B3CD8;
extern int D_001B3CDC;
extern int D_001B3CE0;
extern unsigned char D_001B3CE8;
extern int D_001B3CEC;
extern int D_001B3CF0;
extern struct Obj D_001B3D20;
extern struct Obj D_001B3CF8;
extern int D_001ABF08;

extern unsigned int func_078F38(int value);
extern int func_0A40A8(int index);
extern void func_0181E0(int a0, int a1);
extern int func_0AAEE0(int a0);
extern void func_0B9A18(unsigned int value);
extern int func_021ED8(int category, int selector);
extern int func_021F00(int x, int y);
extern void func_0A0558(int *p);
extern void func_0C1870(void);
extern void func_0A0398(struct Obj *obj);
extern void func_0C28B8(void *s);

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
    return func_021ED8(item, -1) != 0;
}

static __inline__ int IsBlocked(int item)
{
    return func_021F00(item, -1) != 0;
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

void func_0C1930(void)
{
    unsigned int in;
    int item;

    in = func_078F38(0x6B10);
    item = D_001B3C98[D_001B3CD8][D_001B3CD4];
    if (Pressed(in, 0x8)) {
        func_0A40A8(7);
        func_0181E0(4, 0);
    } else if (Pressed(in, 0x1000)) {
        func_0A40A8(0);
        func_0A40A8(7);
        func_0AAEE0(3);
    } else if (Pressed(in, 0x2000)) {
        func_0B9A18(4);
        func_0AAEE0(10);
    } else if (Pressed(in, 0x8000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_001B3CE8 ^= 1;
            func_0A40A8(1);
        }
    } else if (Pressed(in, 0x4000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_001ABF08 = item;
            D_001B3CDC = D_001B3CD4;
            D_001B3CE0 = D_001B3CD8;
            func_0A40A8(1);
            func_0A0558((int *)&D_001B3D20);
        }
    } else if (D_001B3CE8 == 0) {
        if (Pressed(in, 0x10)) {
            func_0A40A8(8);
            D_001B3CD8 = D_001B3CD8 - 1;
            if (D_001B3CD8 < 0)
                D_001B3CD8 = D_001B3CF0;
            func_0C1870();
            func_0A0558((int *)&D_001B3CF8);
        } else if (Pressed(in, 0x40)) {
            func_0A40A8(8);
            D_001B3CD8 = D_001B3CD8 + 1;
            if (3 <= D_001B3CD4) {
                if (1 < D_001B3CD8) {
                    D_001B3CD8 = 2;
                    D_001B3CD4 = 2;
                }
            } else {
                if (D_001B3CF0 < D_001B3CD8)
                    D_001B3CD8 = 0;
            }
            func_0C1870();
            func_0A0558((int *)&D_001B3CF8);
        } else if (Pressed(in, 0x80)) {
            func_0A40A8(8);
            D_001B3CD4 = D_001B3CD4 - 1;
            if (D_001B3CD4 < 0)
                D_001B3CD4 = D_001B3CEC;
            func_0C1870();
            func_0A0558((int *)&D_001B3CF8);
        } else if (Pressed(in, 0x20)) {
            func_0A40A8(8);
            D_001B3CD4 = D_001B3CD4 + 1;
            if (D_001B3CD8 == D_001B3CF0)
                ResetPast(&D_001B3CD4, 2);
            else
                ResetPast(&D_001B3CD4, D_001B3CEC);
            func_0C1870();
            func_0A0558((int *)&D_001B3CF8);
        }
    }
    if (1 < D_001B3CD8)
        Wrap(&D_001B3CD4, 2);
    func_0A0398(&D_001B3CF8);
    func_0A0398(&D_001B3D20);
    func_0C28B8(0);
}

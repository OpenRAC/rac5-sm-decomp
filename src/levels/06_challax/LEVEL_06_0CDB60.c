/* RAC5 role
 * Symbol: func_0CDB60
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
 * Evidence: The grid D_001F3868 holds five columns per row and is indexed
 *   with the row and column globals, which func_0CEAE8 reads the same way.
 *   func_0235D0 and func_0235F8 decide whether an item can be used, and
 *   func_0B0848 is called with a different index for each action. The names of
 *   the screens opened by func_0B7380 are not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0CDB60; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0CDB60 */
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

extern int D_001F3868[][5];
extern int D_001F38A4;
extern int D_001F38A8;
extern int D_001F38AC;
extern int D_001F38B0;
extern unsigned char D_001F38B8;
extern int D_001F38BC;
extern int D_001F38C0;
extern struct Obj D_001F38F0;
extern struct Obj D_001F38C8;
extern int D_001EB908;

extern unsigned int func_080E98(int value);
extern int func_0B0848(int index);
extern void func_019028(int a0, int a1);
extern int func_0B7380(int a0);
extern void func_0C5C40(unsigned int value);
extern int func_0235D0(int category, int selector);
extern int func_0235F8(int x, int y);
extern void func_0AD420(int *p);
extern void func_0CDAA0(void);
extern void func_0AD260(struct Obj *obj);
extern void func_0CEAE8(void *s);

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
    return func_0235D0(item, -1) != 0;
}

static __inline__ int IsBlocked(int item)
{
    return func_0235F8(item, -1) != 0;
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

void func_0CDB60(void)
{
    unsigned int in;
    int item;

    in = func_080E98(0x6B10);
    item = D_001F3868[D_001F38A8][D_001F38A4];
    if (Pressed(in, 0x8)) {
        func_0B0848(7);
        func_019028(4, 0);
    } else if (Pressed(in, 0x1000)) {
        func_0B0848(0);
        func_0B0848(7);
        func_0B7380(3);
    } else if (Pressed(in, 0x2000)) {
        func_0C5C40(4);
        func_0B7380(10);
    } else if (Pressed(in, 0x8000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_001F38B8 ^= 1;
            func_0B0848(1);
        }
    } else if (Pressed(in, 0x4000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_001EB908 = item;
            D_001F38AC = D_001F38A4;
            D_001F38B0 = D_001F38A8;
            func_0B0848(1);
            func_0AD420((int *)&D_001F38F0);
        }
    } else if (D_001F38B8 == 0) {
        if (Pressed(in, 0x10)) {
            func_0B0848(8);
            D_001F38A8 = D_001F38A8 - 1;
            if (D_001F38A8 < 0)
                D_001F38A8 = D_001F38C0;
            func_0CDAA0();
            func_0AD420((int *)&D_001F38C8);
        } else if (Pressed(in, 0x40)) {
            func_0B0848(8);
            D_001F38A8 = D_001F38A8 + 1;
            if (3 <= D_001F38A4) {
                if (1 < D_001F38A8) {
                    D_001F38A8 = 2;
                    D_001F38A4 = 2;
                }
            } else {
                if (D_001F38C0 < D_001F38A8)
                    D_001F38A8 = 0;
            }
            func_0CDAA0();
            func_0AD420((int *)&D_001F38C8);
        } else if (Pressed(in, 0x80)) {
            func_0B0848(8);
            D_001F38A4 = D_001F38A4 - 1;
            if (D_001F38A4 < 0)
                D_001F38A4 = D_001F38BC;
            func_0CDAA0();
            func_0AD420((int *)&D_001F38C8);
        } else if (Pressed(in, 0x20)) {
            func_0B0848(8);
            D_001F38A4 = D_001F38A4 + 1;
            if (D_001F38A8 == D_001F38C0)
                ResetPast(&D_001F38A4, 2);
            else
                ResetPast(&D_001F38A4, D_001F38BC);
            func_0CDAA0();
            func_0AD420((int *)&D_001F38C8);
        }
    }
    if (1 < D_001F38A8)
        Wrap(&D_001F38A4, 2);
    func_0AD260(&D_001F38C8);
    func_0AD260(&D_001F38F0);
    func_0CEAE8(0);
}

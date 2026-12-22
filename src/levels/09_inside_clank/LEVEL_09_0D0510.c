/* RAC5 role
 * Symbol: func_0D0510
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
 * Evidence: The grid D_001EE768 holds five columns per row and is indexed
 *   with the row and column globals, which func_0D1498 reads the same way.
 *   func_0241C0 and func_0241E8 decide whether an item can be used, and
 *   func_0B32D0 is called with a different index for each action. The names of
 *   the screens opened by func_0B9D30 are not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0D0510; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0D0510 */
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

extern int D_001EE768[][5];
extern int D_001EE7A4;
extern int D_001EE7A8;
extern int D_001EE7AC;
extern int D_001EE7B0;
extern unsigned char D_001EE7B8;
extern int D_001EE7BC;
extern int D_001EE7C0;
extern struct Obj D_001EE7F0;
extern struct Obj D_001EE7C8;
extern int D_001E6808;

extern unsigned int func_0849D8(int value);
extern int func_0B32D0(int index);
extern void func_019C18(int a0, int a1);
extern int func_0B9D30(int a0);
extern void func_0C85F0(unsigned int value);
extern int func_0241C0(int category, int selector);
extern int func_0241E8(int x, int y);
extern void func_0AFE90(int *p);
extern void func_0D0450(void);
extern void func_0AFCD0(struct Obj *obj);
extern void func_0D1498(void *s);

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
    return func_0241C0(item, -1) != 0;
}

static __inline__ int IsBlocked(int item)
{
    return func_0241E8(item, -1) != 0;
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

void func_0D0510(void)
{
    unsigned int in;
    int item;

    in = func_0849D8(0x6B10);
    item = D_001EE768[D_001EE7A8][D_001EE7A4];
    if (Pressed(in, 0x8)) {
        func_0B32D0(7);
        func_019C18(4, 0);
    } else if (Pressed(in, 0x1000)) {
        func_0B32D0(0);
        func_0B32D0(7);
        func_0B9D30(3);
    } else if (Pressed(in, 0x2000)) {
        func_0C85F0(4);
        func_0B9D30(10);
    } else if (Pressed(in, 0x8000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_001EE7B8 ^= 1;
            func_0B32D0(1);
        }
    } else if (Pressed(in, 0x4000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_001E6808 = item;
            D_001EE7AC = D_001EE7A4;
            D_001EE7B0 = D_001EE7A8;
            func_0B32D0(1);
            func_0AFE90((int *)&D_001EE7F0);
        }
    } else if (D_001EE7B8 == 0) {
        if (Pressed(in, 0x10)) {
            func_0B32D0(8);
            D_001EE7A8 = D_001EE7A8 - 1;
            if (D_001EE7A8 < 0)
                D_001EE7A8 = D_001EE7C0;
            func_0D0450();
            func_0AFE90((int *)&D_001EE7C8);
        } else if (Pressed(in, 0x40)) {
            func_0B32D0(8);
            D_001EE7A8 = D_001EE7A8 + 1;
            if (3 <= D_001EE7A4) {
                if (1 < D_001EE7A8) {
                    D_001EE7A8 = 2;
                    D_001EE7A4 = 2;
                }
            } else {
                if (D_001EE7C0 < D_001EE7A8)
                    D_001EE7A8 = 0;
            }
            func_0D0450();
            func_0AFE90((int *)&D_001EE7C8);
        } else if (Pressed(in, 0x80)) {
            func_0B32D0(8);
            D_001EE7A4 = D_001EE7A4 - 1;
            if (D_001EE7A4 < 0)
                D_001EE7A4 = D_001EE7BC;
            func_0D0450();
            func_0AFE90((int *)&D_001EE7C8);
        } else if (Pressed(in, 0x20)) {
            func_0B32D0(8);
            D_001EE7A4 = D_001EE7A4 + 1;
            if (D_001EE7A8 == D_001EE7C0)
                ResetPast(&D_001EE7A4, 2);
            else
                ResetPast(&D_001EE7A4, D_001EE7BC);
            func_0D0450();
            func_0AFE90((int *)&D_001EE7C8);
        }
    }
    if (1 < D_001EE7A8)
        Wrap(&D_001EE7A4, 2);
    func_0AFCD0(&D_001EE7C8);
    func_0AFCD0(&D_001EE7F0);
    func_0D1498(0);
}

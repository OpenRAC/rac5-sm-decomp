/* RAC5 role
 * Symbol: func_0D8AF8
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
 * Evidence: The grid D_0021DE28 holds five columns per row and is indexed
 *   with the row and column globals, which func_0D9A80 reads the same way.
 *   func_024B48 and func_024B70 decide whether an item can be used, and
 *   func_0BB828 is called with a different index for each action. The names of
 *   the screens opened by func_0C2298 are not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0D8AF8; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0D8AF8 */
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

extern int D_0021DE28[][5];
extern int D_0021DE64;
extern int D_0021DE68;
extern int D_0021DE6C;
extern int D_0021DE70;
extern unsigned char D_0021DE78;
extern int D_0021DE7C;
extern int D_0021DE80;
extern struct Obj D_0021DEB0;
extern struct Obj D_0021DE88;
extern int D_00215EC8;

extern unsigned int func_08B2B8(int value);
extern int func_0BB828(int index);
extern void func_01A4A8(int a0, int a1);
extern int func_0C2298(int a0);
extern void func_0D0BD8(unsigned int value);
extern int func_024B48(int category, int selector);
extern int func_024B70(int x, int y);
extern void func_0B8190(int *p);
extern void func_0D8A38(void);
extern void func_0B7FD0(struct Obj *obj);
extern void func_0D9A80(void *s);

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
    return func_024B48(item, -1) != 0;
}

static __inline__ int IsBlocked(int item)
{
    return func_024B70(item, -1) != 0;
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

void func_0D8AF8(void)
{
    unsigned int in;
    int item;

    in = func_08B2B8(0x6B10);
    item = D_0021DE28[D_0021DE68][D_0021DE64];
    if (Pressed(in, 0x8)) {
        func_0BB828(7);
        func_01A4A8(4, 0);
    } else if (Pressed(in, 0x1000)) {
        func_0BB828(0);
        func_0BB828(7);
        func_0C2298(3);
    } else if (Pressed(in, 0x2000)) {
        func_0D0BD8(4);
        func_0C2298(10);
    } else if (Pressed(in, 0x8000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_0021DE78 ^= 1;
            func_0BB828(1);
        }
    } else if (Pressed(in, 0x4000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_00215EC8 = item;
            D_0021DE6C = D_0021DE64;
            D_0021DE70 = D_0021DE68;
            func_0BB828(1);
            func_0B8190((int *)&D_0021DEB0);
        }
    } else if (D_0021DE78 == 0) {
        if (Pressed(in, 0x10)) {
            func_0BB828(8);
            D_0021DE68 = D_0021DE68 - 1;
            if (D_0021DE68 < 0)
                D_0021DE68 = D_0021DE80;
            func_0D8A38();
            func_0B8190((int *)&D_0021DE88);
        } else if (Pressed(in, 0x40)) {
            func_0BB828(8);
            D_0021DE68 = D_0021DE68 + 1;
            if (3 <= D_0021DE64) {
                if (1 < D_0021DE68) {
                    D_0021DE68 = 2;
                    D_0021DE64 = 2;
                }
            } else {
                if (D_0021DE80 < D_0021DE68)
                    D_0021DE68 = 0;
            }
            func_0D8A38();
            func_0B8190((int *)&D_0021DE88);
        } else if (Pressed(in, 0x80)) {
            func_0BB828(8);
            D_0021DE64 = D_0021DE64 - 1;
            if (D_0021DE64 < 0)
                D_0021DE64 = D_0021DE7C;
            func_0D8A38();
            func_0B8190((int *)&D_0021DE88);
        } else if (Pressed(in, 0x20)) {
            func_0BB828(8);
            D_0021DE64 = D_0021DE64 + 1;
            if (D_0021DE68 == D_0021DE80)
                ResetPast(&D_0021DE64, 2);
            else
                ResetPast(&D_0021DE64, D_0021DE7C);
            func_0D8A38();
            func_0B8190((int *)&D_0021DE88);
        }
    }
    if (1 < D_0021DE68)
        Wrap(&D_0021DE64, 2);
    func_0B7FD0(&D_0021DE88);
    func_0B7FD0(&D_0021DEB0);
    func_0D9A80(0);
}

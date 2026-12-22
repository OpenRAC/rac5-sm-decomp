/* RAC5 role
 * Symbol: func_0C1E98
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
 * Evidence: The grid D_001A5E18 holds five columns per row and is indexed
 *   with the row and column globals, which func_0C2E20 and the routine at
 *   0x0D40E0 use the same way. func_022210 and func_022238 decide whether an
 *   item can be used, and func_0A4590 is called with a different index for
 *   each action. The routine at LEVEL_01 0x0D3260 is the same routine. The
 *   names of the screens opened by func_0AB448 are not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0C1E98; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0C1E98 */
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

extern int D_001A5E18[][5];
extern int D_001A5E54;
extern int D_001A5E58;
extern int D_001A5E5C;
extern int D_001A5E60;
extern unsigned char D_001A5E68;
extern int D_001A5E6C;
extern int D_001A5E70;
extern struct Obj D_001A5EA0;
extern struct Obj D_001A5E78;
extern int D_0019E088;

extern unsigned int func_07A030(int value);
extern int func_0A4590(int index);
extern void func_018518(int a0, int a1);
extern int func_0AB448(int a0);
extern void func_0B9F80(unsigned int value);
extern int func_022210(int category, int selector);
extern int func_022238(int x, int y);
extern void func_0A0A40(int *p);
extern void func_0C1DD8(void);
extern void func_0A0880(struct Obj *obj);
extern void func_0C2E20(void *s);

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
    return func_022210(item, -1) != 0;
}

static __inline__ int IsBlocked(int item)
{
    return func_022238(item, -1) != 0;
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

void func_0C1E98(void)
{
    unsigned int in;
    int item;

    in = func_07A030(0x6B10);
    item = D_001A5E18[D_001A5E58][D_001A5E54];
    if (Pressed(in, 0x8)) {
        func_0A4590(7);
        func_018518(4, 0);
    } else if (Pressed(in, 0x1000)) {
        func_0A4590(0);
        func_0A4590(7);
        func_0AB448(3);
    } else if (Pressed(in, 0x2000)) {
        func_0B9F80(4);
        func_0AB448(10);
    } else if (Pressed(in, 0x8000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_001A5E68 ^= 1;
            func_0A4590(1);
        }
    } else if (Pressed(in, 0x4000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_0019E088 = item;
            D_001A5E5C = D_001A5E54;
            D_001A5E60 = D_001A5E58;
            func_0A4590(1);
            func_0A0A40((int *)&D_001A5EA0);
        }
    } else if (D_001A5E68 == 0) {
        if (Pressed(in, 0x10)) {
            func_0A4590(8);
            D_001A5E58 = D_001A5E58 - 1;
            if (D_001A5E58 < 0)
                D_001A5E58 = D_001A5E70;
            func_0C1DD8();
            func_0A0A40((int *)&D_001A5E78);
        } else if (Pressed(in, 0x40)) {
            func_0A4590(8);
            D_001A5E58 = D_001A5E58 + 1;
            if (3 <= D_001A5E54) {
                if (1 < D_001A5E58) {
                    D_001A5E58 = 2;
                    D_001A5E54 = 2;
                }
            } else {
                if (D_001A5E70 < D_001A5E58)
                    D_001A5E58 = 0;
            }
            func_0C1DD8();
            func_0A0A40((int *)&D_001A5E78);
        } else if (Pressed(in, 0x80)) {
            func_0A4590(8);
            D_001A5E54 = D_001A5E54 - 1;
            if (D_001A5E54 < 0)
                D_001A5E54 = D_001A5E6C;
            func_0C1DD8();
            func_0A0A40((int *)&D_001A5E78);
        } else if (Pressed(in, 0x20)) {
            func_0A4590(8);
            D_001A5E54 = D_001A5E54 + 1;
            if (D_001A5E58 == D_001A5E70)
                ResetPast(&D_001A5E54, 2);
            else
                ResetPast(&D_001A5E54, D_001A5E6C);
            func_0C1DD8();
            func_0A0A40((int *)&D_001A5E78);
        }
    }
    if (1 < D_001A5E58)
        Wrap(&D_001A5E54, 2);
    func_0A0880(&D_001A5E78);
    func_0A0880(&D_001A5EA0);
    func_0C2E20(0);
}

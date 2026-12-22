/* RAC5 role
 * Symbol: func_0B38A0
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
 * Evidence: The grid D_001595E8 holds five columns per row and is indexed
 *   with the row and column globals, which func_0B4828 and the routine at
 *   0x0D40E0 use the same way. func_01F230 and func_01F258 decide whether an
 *   item can be used, and func_096530 is called with a different index for
 *   each action. The routine at LEVEL_01 0x0D3260 is the same routine. The
 *   names of the screens opened by func_09D0C8 are not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0B38A0, LEVEL_21.REL + 0x0B38A0; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0B38A0 */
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

extern int D_001595E8[][5];
extern int D_00159624;
extern int D_00159628;
extern int D_0015962C;
extern int D_00159630;
extern unsigned char D_00159638;
extern int D_0015963C;
extern int D_00159640;
extern struct Obj D_00159670;
extern struct Obj D_00159648;
extern int D_00151688;

extern unsigned int func_06C700(int value);
extern int func_096530(int index);
extern void func_016A10(int a0, int a1);
extern int func_09D0C8(int a0);
extern void func_0AB988(unsigned int value);
extern int func_01F230(int category, int selector);
extern int func_01F258(int x, int y);
extern void func_0934A8(int *p);
extern void func_0B37E0(void);
extern void func_0932E8(struct Obj *obj);
extern void func_0B4828(void *s);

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
    return func_01F230(item, -1) != 0;
}

static __inline__ int IsBlocked(int item)
{
    return func_01F258(item, -1) != 0;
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

void func_0B38A0(void)
{
    unsigned int in;
    int item;

    in = func_06C700(0x6B10);
    item = D_001595E8[D_00159628][D_00159624];
    if (Pressed(in, 0x8)) {
        func_096530(7);
        func_016A10(4, 0);
    } else if (Pressed(in, 0x1000)) {
        func_096530(0);
        func_096530(7);
        func_09D0C8(3);
    } else if (Pressed(in, 0x2000)) {
        func_0AB988(4);
        func_09D0C8(10);
    } else if (Pressed(in, 0x8000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_00159638 ^= 1;
            func_096530(1);
        }
    } else if (Pressed(in, 0x4000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_00151688 = item;
            D_0015962C = D_00159624;
            D_00159630 = D_00159628;
            func_096530(1);
            func_0934A8((int *)&D_00159670);
        }
    } else if (D_00159638 == 0) {
        if (Pressed(in, 0x10)) {
            func_096530(8);
            D_00159628 = D_00159628 - 1;
            if (D_00159628 < 0)
                D_00159628 = D_00159640;
            func_0B37E0();
            func_0934A8((int *)&D_00159648);
        } else if (Pressed(in, 0x40)) {
            func_096530(8);
            D_00159628 = D_00159628 + 1;
            if (3 <= D_00159624) {
                if (1 < D_00159628) {
                    D_00159628 = 2;
                    D_00159624 = 2;
                }
            } else {
                if (D_00159640 < D_00159628)
                    D_00159628 = 0;
            }
            func_0B37E0();
            func_0934A8((int *)&D_00159648);
        } else if (Pressed(in, 0x80)) {
            func_096530(8);
            D_00159624 = D_00159624 - 1;
            if (D_00159624 < 0)
                D_00159624 = D_0015963C;
            func_0B37E0();
            func_0934A8((int *)&D_00159648);
        } else if (Pressed(in, 0x20)) {
            func_096530(8);
            D_00159624 = D_00159624 + 1;
            if (D_00159628 == D_00159640)
                ResetPast(&D_00159624, 2);
            else
                ResetPast(&D_00159624, D_0015963C);
            func_0B37E0();
            func_0934A8((int *)&D_00159648);
        }
    }
    if (1 < D_00159628)
        Wrap(&D_00159624, 2);
    func_0932E8(&D_00159648);
    func_0932E8(&D_00159670);
    func_0B4828(0);
}

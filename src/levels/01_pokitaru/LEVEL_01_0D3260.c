/* RAC5 role
 * Symbol: func_0D3260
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
 * Evidence: The grid D_00204968 holds five columns per row and is indexed
 *   with the row and column globals, which func_0D41E8 reads the same way.
 *   func_024EC8 and func_024EF0 decide whether an item can be used, and
 *   func_0B6020 is called with a different index for each action. The names of
 *   the screens opened by func_0BCA80 are not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0D3260; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0D3260 */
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

extern int D_00204968[][5];
extern int D_002049A4;
extern int D_002049A8;
extern int D_002049AC;
extern int D_002049B0;
extern unsigned char D_002049B8;
extern int D_002049BC;
extern int D_002049C0;
extern struct Obj D_002049F0;
extern struct Obj D_002049C8;
extern int D_001FCA08;

extern unsigned int func_088020(int value);
extern int func_0B6020(int index);
extern void func_01A828(int a0, int a1);
extern int func_0BCA80(int a0);
extern void func_0CB340(unsigned int value);
extern int func_024EC8(int category, int selector);
extern int func_024EF0(int x, int y);
extern void func_0B2BE0(int *p);
extern void func_0D31A0(void);
extern void func_0B2A20(struct Obj *obj);
extern void func_0D41E8(void *s);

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
    return func_024EC8(item, -1) != 0;
}

static __inline__ int IsBlocked(int item)
{
    return func_024EF0(item, -1) != 0;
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

void func_0D3260(void)
{
    unsigned int in;
    int item;

    in = func_088020(0x6B10);
    item = D_00204968[D_002049A8][D_002049A4];
    if (Pressed(in, 0x8)) {
        func_0B6020(7);
        func_01A828(4, 0);
    } else if (Pressed(in, 0x1000)) {
        func_0B6020(0);
        func_0B6020(7);
        func_0BCA80(3);
    } else if (Pressed(in, 0x2000)) {
        func_0CB340(4);
        func_0BCA80(10);
    } else if (Pressed(in, 0x8000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_002049B8 ^= 1;
            func_0B6020(1);
        }
    } else if (Pressed(in, 0x4000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_001FCA08 = item;
            D_002049AC = D_002049A4;
            D_002049B0 = D_002049A8;
            func_0B6020(1);
            func_0B2BE0((int *)&D_002049F0);
        }
    } else if (D_002049B8 == 0) {
        if (Pressed(in, 0x10)) {
            func_0B6020(8);
            D_002049A8 = D_002049A8 - 1;
            if (D_002049A8 < 0)
                D_002049A8 = D_002049C0;
            func_0D31A0();
            func_0B2BE0((int *)&D_002049C8);
        } else if (Pressed(in, 0x40)) {
            func_0B6020(8);
            D_002049A8 = D_002049A8 + 1;
            if (3 <= D_002049A4) {
                if (1 < D_002049A8) {
                    D_002049A8 = 2;
                    D_002049A4 = 2;
                }
            } else {
                if (D_002049C0 < D_002049A8)
                    D_002049A8 = 0;
            }
            func_0D31A0();
            func_0B2BE0((int *)&D_002049C8);
        } else if (Pressed(in, 0x80)) {
            func_0B6020(8);
            D_002049A4 = D_002049A4 - 1;
            if (D_002049A4 < 0)
                D_002049A4 = D_002049BC;
            func_0D31A0();
            func_0B2BE0((int *)&D_002049C8);
        } else if (Pressed(in, 0x20)) {
            func_0B6020(8);
            D_002049A4 = D_002049A4 + 1;
            if (D_002049A8 == D_002049C0)
                ResetPast(&D_002049A4, 2);
            else
                ResetPast(&D_002049A4, D_002049BC);
            func_0D31A0();
            func_0B2BE0((int *)&D_002049C8);
        }
    }
    if (1 < D_002049A8)
        Wrap(&D_002049A4, 2);
    func_0B2A20(&D_002049C8);
    func_0B2A20(&D_002049F0);
    func_0D41E8(0);
}

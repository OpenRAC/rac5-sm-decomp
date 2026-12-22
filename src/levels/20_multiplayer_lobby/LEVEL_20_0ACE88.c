/* RAC5 role
 * Symbol: func_0ACE88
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
 * Evidence: The grid D_00114EF8 holds five columns per row and is indexed
 *   with the row and column globals, which func_0ADE10 reads the same way.
 *   func_01F590 and func_01F5B8 decide whether an item can be used, and
 *   func_08F6B0 is called with a different index for each action. The names of
 *   the screens opened by func_096438 are not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0ACE88; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0ACE88 */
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

extern int D_00114EF8[][5];
extern int D_00114F34;
extern int D_00114F38;
extern int D_00114F3C;
extern int D_00114F40;
extern unsigned char D_00114F48;
extern int D_00114F4C;
extern int D_00114F50;
extern struct Obj D_00114F80;
extern struct Obj D_00114F58;
extern int D_0010D168;

extern unsigned int func_067228(int value);
extern int func_08F6B0(int index);
extern void func_016950(int a0, int a1);
extern int func_096438(int a0);
extern void func_0A4F70(unsigned int value);
extern int func_01F590(int category, int selector);
extern int func_01F5B8(int x, int y);
extern void func_08BC40(int *p);
extern void func_0ACDC8(void);
extern void func_08BA80(struct Obj *obj);
extern void func_0ADE10(void *s);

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
    return func_01F590(item, -1) != 0;
}

static __inline__ int IsBlocked(int item)
{
    return func_01F5B8(item, -1) != 0;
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

void func_0ACE88(void)
{
    unsigned int in;
    int item;

    in = func_067228(0x6B10);
    item = D_00114EF8[D_00114F38][D_00114F34];
    if (Pressed(in, 0x8)) {
        func_08F6B0(7);
        func_016950(4, 0);
    } else if (Pressed(in, 0x1000)) {
        func_08F6B0(0);
        func_08F6B0(7);
        func_096438(3);
    } else if (Pressed(in, 0x2000)) {
        func_0A4F70(4);
        func_096438(10);
    } else if (Pressed(in, 0x8000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_00114F48 ^= 1;
            func_08F6B0(1);
        }
    } else if (Pressed(in, 0x4000)) {
        if (HasItem(item) && IsUnlocked(item) && !IsBlocked(item)) {
            D_0010D168 = item;
            D_00114F3C = D_00114F34;
            D_00114F40 = D_00114F38;
            func_08F6B0(1);
            func_08BC40((int *)&D_00114F80);
        }
    } else if (D_00114F48 == 0) {
        if (Pressed(in, 0x10)) {
            func_08F6B0(8);
            D_00114F38 = D_00114F38 - 1;
            if (D_00114F38 < 0)
                D_00114F38 = D_00114F50;
            func_0ACDC8();
            func_08BC40((int *)&D_00114F58);
        } else if (Pressed(in, 0x40)) {
            func_08F6B0(8);
            D_00114F38 = D_00114F38 + 1;
            if (3 <= D_00114F34) {
                if (1 < D_00114F38) {
                    D_00114F38 = 2;
                    D_00114F34 = 2;
                }
            } else {
                if (D_00114F50 < D_00114F38)
                    D_00114F38 = 0;
            }
            func_0ACDC8();
            func_08BC40((int *)&D_00114F58);
        } else if (Pressed(in, 0x80)) {
            func_08F6B0(8);
            D_00114F34 = D_00114F34 - 1;
            if (D_00114F34 < 0)
                D_00114F34 = D_00114F4C;
            func_0ACDC8();
            func_08BC40((int *)&D_00114F58);
        } else if (Pressed(in, 0x20)) {
            func_08F6B0(8);
            D_00114F34 = D_00114F34 + 1;
            if (D_00114F38 == D_00114F50)
                ResetPast(&D_00114F34, 2);
            else
                ResetPast(&D_00114F34, D_00114F4C);
            func_0ACDC8();
            func_08BC40((int *)&D_00114F58);
        }
    }
    if (1 < D_00114F38)
        Wrap(&D_00114F34, 2);
    func_08BA80(&D_00114F58);
    func_08BA80(&D_00114F80);
    func_0ADE10(0);
}

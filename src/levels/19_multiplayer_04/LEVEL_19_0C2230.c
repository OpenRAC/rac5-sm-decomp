/* RAC5 role
 * Symbol: func_0C2230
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
 * Evidence: The grid D_001B3998 holds five columns per row and is indexed
 *   with the row and column globals, which func_0C31B8 and the routine at
 *   0x0D40E0 use the same way. func_0224D0 and func_0224F8 decide whether an
 *   item can be used, and func_0A4928 is called with a different index for
 *   each action. The routine at LEVEL_01 0x0D3260 is the same routine. The
 *   names of the screens opened by func_0AB7E0 are not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0C2230; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0C2230 */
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

extern int D_001B3998[][5];
extern int D_001B39D4;
extern int D_001B39D8;
extern int D_001B39DC;
extern int D_001B39E0;
extern unsigned char D_001B39E8;
extern int D_001B39EC;
extern int D_001B39F0;
extern struct Obj D_001B3A20;
extern struct Obj D_001B39F8;
extern int D_001ABC08;

extern unsigned int func_079AA0(int value);
extern int func_0A4928(int index);
extern void func_018898(int a0, int a1);
extern int func_0AB7E0(int a0);
extern void func_0BA318(unsigned int value);
extern int func_0224D0(int category, int selector);
extern int func_0224F8(int x, int y);
extern void func_0A0DD8(int *p);
extern void func_0C2170(void);
extern void func_0A0C18(struct Obj *obj);
extern void func_0C31B8(void *s);

static __inline__ int Pressed(unsigned int in, unsigned int mask)
{
    return in & mask;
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

void func_0C2230(void)
{
    unsigned int in;
    int item;

    in = func_079AA0(0x6B10);
    item = D_001B3998[D_001B39D8][D_001B39D4];
    if (Pressed(in, 0x8)) {
        func_0A4928(7);
        func_018898(4, 0);
    } else if (Pressed(in, 0x1000)) {
        func_0A4928(0);
        func_0A4928(7);
        func_0AB7E0(3);
    } else if (Pressed(in, 0x2000)) {
        func_0BA318(4);
        func_0AB7E0(10);
    } else if (Pressed(in, 0x8000)) {
        if (item != 0 && func_0224D0(item, -1) && !func_0224F8(item, -1)) {
            D_001B39E8 ^= 1;
            func_0A4928(1);
        }
    } else if (Pressed(in, 0x4000)) {
        if (item != 0 && func_0224D0(item, -1) && !func_0224F8(item, -1)) {
            D_001ABC08 = item;
            D_001B39DC = D_001B39D4;
            D_001B39E0 = D_001B39D8;
            func_0A4928(1);
            func_0A0DD8((int *)&D_001B3A20);
        }
    } else if (D_001B39E8 == 0) {
        if (Pressed(in, 0x10)) {
            func_0A4928(8);
            D_001B39D8 = D_001B39D8 - 1;
            if (D_001B39D8 < 0)
                D_001B39D8 = D_001B39F0;
            func_0C2170();
            func_0A0DD8((int *)&D_001B39F8);
        } else if (Pressed(in, 0x40)) {
            func_0A4928(8);
            D_001B39D8 = D_001B39D8 + 1;
            if (3 <= D_001B39D4) {
                if (1 < D_001B39D8) {
                    D_001B39D8 = 2;
                    D_001B39D4 = 2;
                }
            } else {
                if (D_001B39F0 < D_001B39D8)
                    D_001B39D8 = 0;
            }
            func_0C2170();
            func_0A0DD8((int *)&D_001B39F8);
        } else if (Pressed(in, 0x80)) {
            func_0A4928(8);
            D_001B39D4 = D_001B39D4 - 1;
            if (D_001B39D4 < 0)
                D_001B39D4 = D_001B39EC;
            func_0C2170();
            func_0A0DD8((int *)&D_001B39F8);
        } else if (Pressed(in, 0x20)) {
            func_0A4928(8);
            D_001B39D4 = D_001B39D4 + 1;
            if (D_001B39D8 == D_001B39F0)
                ResetPast(&D_001B39D4, 2);
            else
                ResetPast(&D_001B39D4, D_001B39EC);
            func_0C2170();
            func_0A0DD8((int *)&D_001B39F8);
        }
    }
    if (1 < D_001B39D8)
        Wrap(&D_001B39D4, 2);
    func_0A0C18(&D_001B39F8);
    func_0A0C18(&D_001B3A20);
    func_0C31B8(0);
}

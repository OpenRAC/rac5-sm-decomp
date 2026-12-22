/* RAC5 role
 * Symbol: func_0D1808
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
 * Evidence: The grid D_001F3CE8 holds five columns per row and is indexed
 *   with the row and column globals, which func_0D2790 and the routine at
 *   0x0D40E0 use the same way. func_023E60 and func_023E88 decide whether an
 *   item can be used, and func_0B45C8 is called with a different index for
 *   each action. The routine at LEVEL_01 0x0D3260 is the same routine. The
 *   names of the screens opened by func_0BB028 are not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0D1808; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0D1808 */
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

extern int D_001F3CE8[][5];
extern int D_001F3D24;
extern int D_001F3D28;
extern int D_001F3D2C;
extern int D_001F3D30;
extern unsigned char D_001F3D38;
extern int D_001F3D3C;
extern int D_001F3D40;
extern struct Obj D_001F3D70;
extern struct Obj D_001F3D48;
extern int D_001EBD88;

extern unsigned int func_085978(int value);
extern int func_0B45C8(int index);
extern void func_019DC0(int a0, int a1);
extern int func_0BB028(int a0);
extern void func_0C98E8(unsigned int value);
extern int func_023E60(int category, int selector);
extern int func_023E88(int x, int y);
extern void func_0B11A0(int *p);
extern void func_0D1748(void);
extern void func_0B0FE0(struct Obj *obj);
extern void func_0D2790(void *s);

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

void func_0D1808(void)
{
    unsigned int in;
    int item;

    in = func_085978(0x6B10);
    item = D_001F3CE8[D_001F3D28][D_001F3D24];
    if (Pressed(in, 0x8)) {
        func_0B45C8(7);
        func_019DC0(4, 0);
    } else if (Pressed(in, 0x1000)) {
        func_0B45C8(0);
        func_0B45C8(7);
        func_0BB028(3);
    } else if (Pressed(in, 0x2000)) {
        func_0C98E8(4);
        func_0BB028(10);
    } else if (Pressed(in, 0x8000)) {
        if (item != 0 && func_023E60(item, -1) && !func_023E88(item, -1)) {
            D_001F3D38 ^= 1;
            func_0B45C8(1);
        }
    } else if (Pressed(in, 0x4000)) {
        if (item != 0 && func_023E60(item, -1) && !func_023E88(item, -1)) {
            D_001EBD88 = item;
            D_001F3D2C = D_001F3D24;
            D_001F3D30 = D_001F3D28;
            func_0B45C8(1);
            func_0B11A0((int *)&D_001F3D70);
        }
    } else if (D_001F3D38 == 0) {
        if (Pressed(in, 0x10)) {
            func_0B45C8(8);
            D_001F3D28 = D_001F3D28 - 1;
            if (D_001F3D28 < 0)
                D_001F3D28 = D_001F3D40;
            func_0D1748();
            func_0B11A0((int *)&D_001F3D48);
        } else if (Pressed(in, 0x40)) {
            func_0B45C8(8);
            D_001F3D28 = D_001F3D28 + 1;
            if (3 <= D_001F3D24) {
                if (1 < D_001F3D28) {
                    D_001F3D28 = 2;
                    D_001F3D24 = 2;
                }
            } else {
                if (D_001F3D40 < D_001F3D28)
                    D_001F3D28 = 0;
            }
            func_0D1748();
            func_0B11A0((int *)&D_001F3D48);
        } else if (Pressed(in, 0x80)) {
            func_0B45C8(8);
            D_001F3D24 = D_001F3D24 - 1;
            if (D_001F3D24 < 0)
                D_001F3D24 = D_001F3D3C;
            func_0D1748();
            func_0B11A0((int *)&D_001F3D48);
        } else if (Pressed(in, 0x20)) {
            func_0B45C8(8);
            D_001F3D24 = D_001F3D24 + 1;
            if (D_001F3D28 == D_001F3D40)
                ResetPast(&D_001F3D24, 2);
            else
                ResetPast(&D_001F3D24, D_001F3D3C);
            func_0D1748();
            func_0B11A0((int *)&D_001F3D48);
        }
    }
    if (1 < D_001F3D28)
        Wrap(&D_001F3D24, 2);
    func_0B0FE0(&D_001F3D48);
    func_0B0FE0(&D_001F3D70);
    func_0D2790(0);
}

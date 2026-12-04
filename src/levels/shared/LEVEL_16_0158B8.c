/* Refresh the multiplayer channels and refill the two player objects. */
struct Obj;

extern char *D_001A1AB4;
extern int D_001D04A0;
extern struct Obj D_001E4090;
extern struct Obj D_001E7A80;

extern int func_022890(unsigned int row, int column);
extern int func_022AC8(unsigned int row, int mode, int column, int flag);
extern void func_022D20(int mode, int column);
extern void func_112E88(struct Obj *obj);

void func_0158B8(void)
{
    unsigned int i;

    func_022AC8(2, 1, -1, (unsigned char)(func_022890(2, -1) ^ 1));
    func_022AC8(4, 1, -1, (unsigned char)(func_022890(4, -1) ^ 1));
    func_022AC8(16, 1, -1, (unsigned char)(func_022890(16, -1) ^ 1));

    switch (*(int *)(D_001A1AB4 + 0x1C6C)) {
    case 3:
    case 4:
        break;
    case 5:
        func_022AC8(17, 1, -1, (unsigned char)(func_022890(17, -1) ^ 1));
        break;
    case 6:
        break;
    case 7:
        func_022AC8(17, 1, -1, (unsigned char)(func_022890(17, -1) ^ 1));
        break;
    case 8:
    case 9:
    case 10:
        break;
    }

    for (i = 0; i < 2; ++i)
        func_022D20(D_001D04A0, i);
    for (i = 0; i < 2; ++i) {
        struct Obj *obj;

        switch (i) {
        case 1:
            obj = &D_001E7A80;
            break;
        case 0:
        default:
            obj = &D_001E4090;
            break;
        }
        func_112E88(obj);
    }
}

/* USA LEVEL_16 at 0x0158B8. Pinned GNU EE and SN reproduce 384 code bytes
   and a 32-byte table across five placements with reviewed local bindings.
   Reconcile the channel query declarations with its unsigned row input
   and verify the complete modules before promotion. */

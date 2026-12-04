/* Update the active frontend prompt and translate the accepted button to a result. */
/* USA REL, representative placement. 12 code words differ, first at +0x0C. The table is exact.
   Revisit after the following evidence is available. Check the lifetime of the choice and result values across the shared button path. */
typedef struct DrawObject DrawObject;

typedef struct {
    unsigned char pad00[8];
    unsigned int panel;
    unsigned char pad0C[0x18 - 0x0C];
} Prompt;

extern int D_0003018C, D_00030190, D_00030198;
extern int D_000301A8, D_000301AC, D_000301B8;
extern unsigned char D_000301B4;
extern Prompt D_000301C0[];
extern DrawObject D_0012D230;

extern int func_0205B8(int);
extern void func_013EC0(int);
extern void func_00AC18(DrawObject *, unsigned int, unsigned char, unsigned char,
                        unsigned char, unsigned char);
extern int func_00FF68(unsigned int, int);
extern int func_0145C8(int);

void func_0138D0(int buttons)
{
    int has_input = func_0205B8(1);
    unsigned int frame;
    unsigned int decline_button;

    if (D_000301AC != 0) {
        --D_000301AC;
        return;
    }
    D_000301A8 = 0;
    if (D_0003018C == 0) {
        return;
    }
    if (--D_0003018C == 0) {
        func_013EC0(0);
        return;
    }

    func_00AC18(&D_0012D230, 0xB0000000u, 0x20, 0x20, 3, 0);
    if (has_input && D_000301B4) {
        D_00030198 = 5;
    }
    if (D_00030198) {
        --D_00030198;
        return;
    }

    /* The retail prompt update includes a three-iteration delay. */
    for (frame = 0; frame < 3; ++frame) {
    }

    switch (D_00030190) {
    case 0:
        break;
    case 2:
        func_00FF68(D_000301C0[D_000301B8].panel, 1);
        if (buttons & 0x1000) {
            D_000301A8 = 2;
            func_0145C8(0);
            func_0145C8(7);
        }
        break;
    case 1:
        func_00FF68(D_000301C0[D_000301B8].panel, 1);
        if (buttons & 0x4000) {
            D_000301A8 = 1;
            func_0145C8(1);
        }
        break;
    case 3:
        func_00FF68(D_000301C0[D_000301B8].panel, 1);
        if (buttons & 0x1000) {
            goto accept;
        }
        decline_button = buttons & 0x8000;
        goto check_decline;
    case 6:
        func_00FF68(D_000301C0[D_000301B8].panel, 1);
        if (buttons & 0x1000) {
            goto accept;
        }
        decline_button = buttons & 0x4000;
        goto check_decline;
    case 5:
        func_00FF68(D_000301C0[D_000301B8].panel, 1);
        if (buttons & 0x1000) {
accept:
            func_0145C8(0);
            func_0145C8(7);
            D_000301A8 = 2;
            break;
        }
        decline_button = buttons & 0x2000;
check_decline:
        if (decline_button) {
            func_0145C8(1);
            func_0145C8(7);
            D_000301A8 = 1;
        }
        break;
    case 4:
        func_00FF68(D_000301C0[D_000301B8].panel, 1);
        if (buttons & 0x8000) {
            func_0145C8(0);
            func_0145C8(7);
            D_000301A8 = 3;
        } else if (buttons & 0x2000) {
            func_0145C8(1);
            func_0145C8(7);
            D_000301A8 = 4;
        }
        break;
    default:
        D_000301A8 = 0;
        break;
    }
}

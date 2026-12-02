/* USA LEVEL_16.REL 0x1176A8, 976 bytes.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Representative link: 960/976 bytes, 211 differing words, first at +0x40.
 * Reopen with the mode writers and the original counter update layout.
 */

typedef struct ModeTotals {
    unsigned int reserved_00;
    unsigned int primary;
    unsigned int secondary;
    unsigned int row_sum;
    unsigned int column_sum;
    unsigned int diagonal;
    unsigned int reserved_18;
    unsigned int extra_1C;
    unsigned int extra_20;
} ModeTotals;

typedef struct MatchTotals {
    unsigned char prefix[8];
    ModeTotals modes[3];
    unsigned int counters[16][2];
} MatchTotals;

typedef struct ActivePlayer {
    unsigned char prefix[0xF8];
    int slot;
    int id;
} ActivePlayer;

extern ActivePlayer D_001E4090;
extern unsigned char D_001B84E0;
extern unsigned int D_002DFC38[4][4], D_002DFC78[4];
extern unsigned int D_002DFCB8[4], D_002DFCC8[4];
extern unsigned int D_002DFDD0[24], D_002DFE30[24];

extern MatchTotals *func_117678(void);
extern int func_1154D8(void);
extern unsigned int func_115598(void);
extern int func_1154C8(void);
extern int func_115588(void);
extern unsigned int func_112E00(void);

void func_1176A8(void)
{
    MatchTotals *totals = func_117678();
    int slot = D_001E4090.slot;
    ModeTotals *mode = 0;
    unsigned int primary = 0;
    unsigned int secondary = 0;
    unsigned int row = 0;
    unsigned int column = 0;
    unsigned int diagonal;
    unsigned int i;
    unsigned int (*counters)[2];

    if (func_1154D8() != 0 || totals == 0) {
        return;
    }
    if (D_001B84E0 && func_115598() < 2) {
        return;
    }

    diagonal = D_002DFC38[slot][slot];
    for (i = 0; i < 4; i++) {
        column += D_002DFC38[i][slot];
    }
    for (i = 0; i < 4; i++) {
        row += D_002DFC38[slot][i];
    }
    row -= diagonal;
    column += D_002DFC78[slot];

    if (func_1154C8() == 0) {
        if (func_115588() == D_001E4090.id) {
            primary = 1;
        } else {
            secondary = func_115588() != -1;
        }
    }

    switch (func_112E00()) {
    case 0:
        mode = &totals->modes[0];
        mode->extra_1C += D_002DFCB8[slot];
        break;
    case 1:
        mode = &totals->modes[1];
        break;
    case 2:
        mode = &totals->modes[2];
        mode->extra_1C += D_002DFCB8[slot];
        mode->extra_20 += D_002DFCC8[slot];
        break;
    }

    /* The original path also accesses the unset record for modes outside 0 through 2. */
    mode->primary += primary;
    mode->secondary += secondary;
    mode->row_sum += row;
    mode->column_sum += column;
    mode->diagonal += diagonal;

    counters = totals->counters;
    for (i = 0; i < 16; i++) {
        counters[i][0] += D_002DFDD0[i];
        counters[i][1] += D_002DFE30[i];
    }
    counters[6][0] += D_002DFDD0[15];
    counters[9][0] += D_002DFDD0[16];
    counters[7][0] += D_002DFDD0[17];
    counters[14][0] += D_002DFDD0[18];
    counters[12][0] += D_002DFDD0[19];
    counters[12][0] += D_002DFDD0[20];
    counters[11][0] += D_002DFDD0[21];
    counters[11][0] += D_002DFDD0[22];
    counters[5][0] += D_002DFDD0[23];
    counters[6][1] += D_002DFE30[15];
    counters[9][1] += D_002DFE30[16];
    counters[7][1] += D_002DFE30[17];
    counters[14][1] += D_002DFE30[18];
    counters[12][1] += D_002DFE30[19];
    counters[12][1] += D_002DFE30[20];
    counters[11][1] += D_002DFE30[21];
    counters[11][1] += D_002DFE30[22];
    counters[5][1] += D_002DFE30[23];
}

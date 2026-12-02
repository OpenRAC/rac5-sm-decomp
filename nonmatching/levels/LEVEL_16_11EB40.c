/*
 * Clears and sums the three nine-counter rows, then binds the display
 * descriptors to the aggregate counters and the selected statistics record.
 *
 * 860 of 856 bytes with 177 different words at the level 16 link, first
 * at +0x50. The named memset reaches its original offset. Recover the
 * original counter-address lifetimes before adjusting store order.
 */
typedef union {
    unsigned int text_id;
    unsigned int *counter;
} StatColumn;

typedef struct {
    unsigned int label;
    StatColumn columns[2];
    unsigned char display[0x20];
} StatDisplay;

extern unsigned int D_002E1660[9];
extern StatDisplay D_001BAE18[];
extern StatDisplay D_001BAF78[];
extern StatDisplay D_001BB108[];
extern StatDisplay D_001BB268[];
extern StatDisplay D_001BB420[];

extern int func_117678(void);
extern void *memset(void *destination, int byte, unsigned int size);

void func_11EB40(void)
{
    unsigned int *stats = (unsigned int *)func_117678();
    int row;
    unsigned int col;

    memset(D_002E1660, 0, sizeof(D_002E1660));
    for (row = 0; row < 3; ++row) {
        unsigned int *source = stats + 2 + row * 9;
        unsigned int *sum = D_002E1660;

        for (col = 0; col < 9; ++col)
            *sum++ += *source++;
    }

    D_001BAE18[6].columns[0].counter = &D_002E1660[5];
    D_001BAF78[7].columns[0].counter = &stats[9];
    D_001BB108[6].columns[0].counter = &stats[16];
    D_001BB268[8].columns[0].counter = &stats[28];

    D_001BAE18[2].columns[0].counter = &D_002E1660[1];
    D_001BAE18[3].columns[0].counter = &D_002E1660[2];
    D_001BAE18[4].columns[0].counter = &D_002E1660[3];
    D_001BAE18[5].columns[0].counter = &D_002E1660[4];
    D_001BAF78[1].columns[0].counter = &stats[2];
    D_001BAF78[2].columns[0].counter = &stats[3];
    D_001BAF78[3].columns[0].counter = &stats[4];
    D_001BAF78[4].columns[0].counter = &stats[5];
    D_001BAF78[5].columns[0].counter = &stats[6];
    D_001BAF78[6].columns[0].counter = &stats[7];
    D_001BB108[1].columns[0].counter = &stats[11];
    D_001BB108[2].columns[0].counter = &stats[12];
    D_001BB108[3].columns[0].counter = &stats[13];
    D_001BB108[4].columns[0].counter = &stats[14];
    D_001BB108[5].columns[0].counter = &stats[15];
    D_001BB268[1].columns[0].counter = &stats[20];
    D_001BB268[2].columns[0].counter = &stats[21];
    D_001BB268[3].columns[0].counter = &stats[22];
    D_001BB268[5].columns[0].counter = &stats[24];
    D_001BB268[6].columns[0].counter = &stats[25];
    D_001BB268[7].columns[0].counter = &stats[27];
    D_001BB268[4].columns[0].counter = &stats[23];
    D_001BB420[1].columns[0].counter = &stats[29];
    D_001BB420[2].columns[0].counter = &stats[31];
    D_001BB420[3].columns[0].counter = &stats[33];
    D_001BB420[4].columns[0].counter = &stats[35];
    D_001BB420[5].columns[0].counter = &stats[39];
    D_001BB420[6].columns[0].counter = &stats[43];
    D_001BAE18[1].columns[0].counter = D_002E1660;
    D_001BB420[7].columns[0].counter = &stats[45];
    D_001BB420[10].columns[1].counter = &stats[54];
    D_001BB420[8].columns[0].counter = &stats[47];
    D_001BB420[9].columns[0].counter = &stats[51];
    D_001BB420[10].columns[0].counter = &stats[53];
    D_001BB420[1].columns[1].counter = &stats[30];
    D_001BB420[2].columns[1].counter = &stats[32];
    D_001BB420[3].columns[1].counter = &stats[34];
    D_001BB420[4].columns[1].counter = &stats[36];
    D_001BB420[5].columns[1].counter = &stats[40];
    D_001BB420[6].columns[1].counter = &stats[44];
    D_001BB420[7].columns[1].counter = &stats[46];
    D_001BB420[8].columns[1].counter = &stats[48];
    D_001BB420[9].columns[1].counter = &stats[52];
}

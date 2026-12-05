struct DisplayRecord {
    char reserved_00[8];
    int state;
    char reserved_0c[4];
    int value;
    char reserved_14[0x58];
};

extern struct DisplayRecord D_00201518[];
extern int D_00201264;

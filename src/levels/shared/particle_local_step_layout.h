struct Part {
    char pad00[6];
    unsigned char phase;
    char pad07[0x37];
    short phase_step;
};

extern void func_0E3650(struct Part *part);

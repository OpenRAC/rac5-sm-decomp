struct Ent {
    char pad0[0x29];
    unsigned char f29;
    char pad2A[2];
    int f2C;
};

extern char ARRIVAL_MESSAGE[];
extern unsigned int ARRIVAL_COUNT;
extern void ARRIVAL_LOGGER(char *message, int code, unsigned int tag);

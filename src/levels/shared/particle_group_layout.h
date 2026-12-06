typedef struct PAR_Group {
    struct PAR_Group *list[4];
    short count;
    unsigned char mode;
    unsigned char max;
} PAR_Group;

typedef struct {
    unsigned char pad[8];
    unsigned short size;
    unsigned char pad2[0x1E];
} tParBlock;

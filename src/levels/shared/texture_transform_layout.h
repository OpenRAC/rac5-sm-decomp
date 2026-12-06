typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct {
    unsigned char pad[4];
    unsigned char *data;
    unsigned char *tag;
} tDisplayList;

typedef struct {
    unsigned char b[16];
} tTag;

typedef struct {
    char pad[0x54];
    tDisplayList *current;
} DisplayBuffer;

extern DisplayBuffer db_dlist;
extern tTag g_cntTag;

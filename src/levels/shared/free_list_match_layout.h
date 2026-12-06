typedef struct {
    int first_offset;
    int stride;
} PoolLayout;

typedef struct {
    char unknown[0x14];
    PoolLayout *layout;
} PoolOwner;

typedef struct {
    int used;
    unsigned char *head;
} PoolHeader;

typedef struct {
    char unknown0[0xC];
    PoolHeader *header;
    char unknown10[4];
    int count;
} PoolBlock;

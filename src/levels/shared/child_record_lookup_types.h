typedef struct Record34 {
    char unused00[0x20];
    int key;
    char unused24[0x10];
} Record34;

typedef struct Record44 {
    char unused00[4];
    Record34 *children;
    char unused08[0x1C];
    int key;
    char unused28[0x14];
    unsigned char child_count;
    char unused3D[7];
} Record44;

typedef struct Table {
    char unused00[0x34];
    Record44 *records;
    int record_count;
} Table;

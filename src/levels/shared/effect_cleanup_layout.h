struct Rec {
    char pad00[0xC];
    char *w0C;
    char pad10[0x28];
    char *w38;
    char *w3C;
    char pad40[0x145];
    unsigned char b185;
};

struct Obj {
    char pad00[0x58];
    struct Rec *rec;
};

typedef void (*DispatchCallback)(char *, struct Obj *, int);
struct DispatchPrefix { DispatchCallback callback; };

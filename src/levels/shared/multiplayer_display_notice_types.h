typedef struct Player {
    char unused[0xFC];
    int display_id;
} Player;

typedef struct {
    Player *player;
    char unused[0x24];
    unsigned int flags;
} Context;

typedef struct {
    char unused[0x58];
    Context *context;
} Object;

typedef struct {
    Player *player;
} DisplayEvent;

extern char D_001D3660[];
extern char D_001D3670[];
extern char D_002E4B58[];
extern void func_0A7FA8(void *first, void *second);
extern void *func_1165C8(void *player);
extern char *func_10F330(int key);
extern int sprintf(char *out, const char *format, ...);
extern void func_115560(int id);
extern void func_0A8098(void *first, void *second, void *third);

/* Claim the background file command slot under the retail interrupt protocol. */
typedef struct {
    unsigned char argument_storage[0xA18];
    int command;
} BackgroundFileState;

extern BackgroundFileState ps2fio_ctx;
extern int DIntr(void);
extern int EIntr(void);

int ps2fioBglock(int command) {
    DIntr();
    if (ps2fio_ctx.command != 0) {
        return -0x40E;
    }
    ps2fio_ctx.command = command;
    EIntr();
    return 0;
}

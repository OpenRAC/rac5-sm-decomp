/* USA boot asyncCmdSync, 200 body bytes.
 * Measured 10 December 2026: all 200 body bytes are exact after an isolated
 * SN link under sdk991111sq -O2 -G0 -fexceptions with the GNU assembler.
 * Exception support changes the layout of the final reply test.
 * Rebuilt tools; unaccepted witness.
 */
/* USA boot. Pinned ProDG with pinned GNU as links 208 of 200 bytes with 34 differing words,
   starting at +0x20. Revisit the two semaphore paths and return-value scheduling. */
/* Wait for or poll an asynchronous file request and collect its outputs. */
typedef struct {
    unsigned char before_command[0xA18];
    int command;
    unsigned int argument;
} BackgroundFileState;

extern BackgroundFileState ps2fio_ctx;
extern int D_01FD4C70;
extern unsigned int D_01FD4C5C;
extern unsigned long long D_01FD4C60;
extern int WaitSema(int id);
extern int PollSema(int id);

int asyncCmdSync(int operation, unsigned int *argument, unsigned long long *reply)
{
    int status;
    switch (operation) {
        case 0:
            WaitSema(D_01FD4C70);
            if (argument != 0)
                *argument = D_01FD4C5C;
            if (reply != 0)
                *reply = D_01FD4C60;
            return 1;
        case 1:
            status = PollSema(D_01FD4C70);
            if (argument != 0) {
                if (ps2fio_ctx.command != 0)
                    *argument = ps2fio_ctx.command;
                else
                    *argument = ps2fio_ctx.argument;
            }
            if (reply != 0)
                *reply = D_01FD4C60;
            return status != -1;
        default:
            return -22;
    }
}

/* RAC5 role
 * Symbol: asyncCmdSync
 * Name: asyncCmdSync
 * Kind: recovered
 * Subsystem: File I/O / Asynchronous requests
 * Confidence: high
 * Behavior: Waits for an asynchronous file request in mode 0 or polls it in
 *   mode 1. Stores the request argument and the 64-bit reply where the caller
 *   asks for them. Returns 1 when the request is complete, 0 when it is still
 *   running and -22 for another mode.
 * Evidence: The boot symbol table names this address and higIoWaitAsync__FiPUi
 *   calls it. The semaphore id is in D_01FD4C70. In poll mode the argument
 *   comes from the command word when that is not zero.
 * Scope: SCUS_976.15, BOOT 0x01EBD830, one placement
 */

/* USA boot 0x01EBD830, 200 bytes. Exception support changes the layout of the
 * final reply test.
 */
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

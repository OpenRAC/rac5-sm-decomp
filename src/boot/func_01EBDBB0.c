/*
 * USA boot SCUS_976.15 func_01EBDBB0 at 0x01EBDBB0.
 * Pinned prodg2953 compiler and GNU assembler. The isolated SN link
 * reproduces all 72 body bytes.
 * Unregister the power-off callback, terminate and delete the recorded
 * thread, then delete its semaphore. The thread ID is reloaded for deletion.
 */

typedef void (*PowerOffCallback)(void *);

extern PowerOffCallback scePowerOffHandler(PowerOffCallback handler, void *argument);
extern int TerminateThread(int id);
extern int DeleteThread(int id);
extern int DeleteSema(int id);
extern int D_01FD8D50;
extern int D_01FD8D54;

void func_01EBDBB0(void)
{
    scePowerOffHandler(0, 0);
    TerminateThread(D_01FD8D50);
    DeleteThread(D_01FD8D50);
    DeleteSema(D_01FD8D54);
}

/* USA boot sceCdTrayReq, 236 body bytes.
 * Measured 10 December 2026: all 236 body bytes are exact after an isolated
 * SN link under sdk991111 -O2 -G0 with the GNU assembler. The command
 * semaphore is read as a volatile global, and the reply fields are read
 * from the uncached result buffer without further qualifiers.
 * Rebuilt tools; unaccepted witness.
 */
extern int _sceCd_scmd_prechk(int command);
extern int sceSifCallRpc(void *client, int function, int mode, void *send,
                        int send_size, void *receive, int receive_size,
                        void (*end_function)(void *), void *end_parameter);
extern void sceSifWriteBackDCache(void *start, int size);
extern int SignalSema(int id);
extern int _sceCd_cd_scmd[];
extern volatile int _sceCd_scmd_semid;
extern int _sceCd_scmdsdata[];
extern int _sceCd_scmdrdata[];

int sceCdTrayReq(int request, unsigned int *tray_count)
{
    int result;
    int *send = _sceCd_scmdsdata;

    if (_sceCd_scmd_prechk(26) == 0)
        return -1;

    _sceCd_scmdsdata[0] = request;
    sceSifWriteBackDCache(send, 4);
    if (sceSifCallRpc(_sceCd_cd_scmd, 5, 0, send, 4,
                      _sceCd_scmdrdata, 8, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return -1;
    }

    if (tray_count != 0)
        *tray_count = *(const unsigned int *)
            ((unsigned int)(_sceCd_scmdrdata + 1) | 0x20000000);
    result = *(const unsigned int *)
        ((unsigned int)_sceCd_scmdrdata | 0x20000000);
    SignalSema(_sceCd_scmd_semid);
    return result;
}

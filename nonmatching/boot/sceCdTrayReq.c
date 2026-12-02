/* USA boot 01EC3988.
 * sdk991111 -O2 -G0 links 236 of 236 bytes with 17 differing words, first at
 * +0x80.
 * The synchronous RPC reads the optional tray count and result from the
 * uncached response. Retry the two post-RPC semaphore call delay slots with
 * the existing RPC contract.
 */
extern int _sceCd_scmd_prechk(int command);
extern int sceSifCallRpc(void *client, int function, int mode, void *send,
                        int send_size, void *receive, int receive_size,
                        void (*end_function)(void *), void *end_parameter);
extern void sceSifWriteBackDCache(void *start, int size);
extern int SignalSema(int id);
extern int _sceCd_cd_scmd[];
extern int _sceCd_scmd_semid;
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
        *tray_count = *(const volatile unsigned int *)
            ((unsigned int)(_sceCd_scmdrdata + 1) | 0x20000000);
    result = *(const volatile unsigned int *)
        ((unsigned int)_sceCd_scmdrdata | 0x20000000);
    SignalSema(_sceCd_scmd_semid);
    return result;
}

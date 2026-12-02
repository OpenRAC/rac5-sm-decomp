/* snd_GetLastLoadError 0x01E95C58..0x01E95CB0 */
extern int gLocalLoadError; /* 0x01EF6A80 */
extern int snd_SendIOPCommandAndWait(unsigned int command, int send_size, const void *data);

int snd_GetLastLoadError(void) {
    int error = gLocalLoadError;

    if (error == 0) {
        error = snd_SendIOPCommandAndWait(0x52, 0, 0);
    } else {
        gLocalLoadError = 0;
    }
    return error;
}

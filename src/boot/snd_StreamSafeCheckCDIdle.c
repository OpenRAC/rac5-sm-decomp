extern int snd_SendIOPCommandAndWait(unsigned int command, int send_size, const void *data);

int snd_StreamSafeCheckCDIdle(int handle) {
    return snd_SendIOPCommandAndWait(0x36, 4, &handle);
}

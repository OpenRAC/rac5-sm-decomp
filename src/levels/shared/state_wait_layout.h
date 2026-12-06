struct StateWaitObject {
    char pad_00[0x18];
    int state;
};

extern struct StateWaitObject *WAIT_OBJECT;

int DelayThread(int microseconds);

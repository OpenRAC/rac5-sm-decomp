extern int asyncCmdSync(int command, unsigned int *argument,
                        unsigned long long *reply);

int higIoWaitAsync__FiPUi(int handle, unsigned int *result)
{
    unsigned long long reply;
    int status = asyncCmdSync(0, result, &reply);
    *result = (unsigned int)reply;
    return status;
}

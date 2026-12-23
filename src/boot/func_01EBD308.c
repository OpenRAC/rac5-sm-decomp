/* RAC5 role
 * Symbol: func_01EBD308
 * Name: FileRequestThread
 * Kind: descriptive
 * Subsystem: File I/O / Asynchronous requests
 * Confidence: high
 * Behavior: Worker thread of the asynchronous file requests. Waits for a
 *   request, runs the file function that the command number 1 to 45 selects
 *   with the arguments of the request record, stores the 64-bit result and the
 *   finished command and signals the end. It does not return.
 * Evidence: asyncInit creates the thread with this entry and passes
 *   ps2fio_ctx. The body waits for ps2fio_sema and signals D_01FD4C70, which
 *   asyncCmdSync waits for. Command 28 always stores the result 0.
 * Scope: SCUS_976.15, BOOT 0x01EBD308, one placement
 */

/* USA boot 0x01EBD308, 1120 bytes. */
typedef struct {
    char path[0x400];
    char second_path[0x400];
    char partition[0x100];
    char mount[0x100];
    int argument[3];
    int unassigned_a0c;
    long offset;
    int command;
    int finished_command;
    long result;
} FileRequest;

extern int ps2fio_sema;
extern int D_01FD4C70[1];   /* signalled at the end of a request */
extern int WaitSema(int);
extern int SignalSema(int);
extern void ExitDeleteThread(void);
extern int ps2fioInitializeDevice(const char *device, const char *argument);
extern int ps2fioShutdownDevice(const char *device);
extern int ps2fioGetDeviceStatus(const char *device, void *status);
extern int ps2fioOpen(const char *path, int flags, unsigned short mode);
extern int ps2fioRead(int fd, void *buffer, int size);
extern long ps2fioLseek(int fd, long offset, int whence);
extern int ps2fioWrite(int fd, void *buffer, int size);
extern int ps2fioClose(int fd);
extern int ps2fioDopen(const char *path);
extern int ps2fioDread(int fd, void *buffer, int size);
extern int ps2fioDclose(int fd);
extern int ps2fioGetStat(const char *path, void *stat);
extern int ps2fioChStat(const char *path, void *stat, int mask);
extern int ps2fioRename(const char *old_path, const char *new_path);
extern int ps2fioRemoveDir(char *path);
extern int ps2fioRemoveFile(const char *path);
extern int ps2fioMkdir(const char *path, int mode);
extern int ps2fioFormatDevice(const char *device);
extern int ps2fioUnformatDevice(const char *device);
extern int ps2fioFlush(unsigned int fd);
extern int ps2fioSync(const char *device);
extern int ps2fioCreatePartition(const char *device, const char *partition, const char *options,
                                 int size, int flags);
extern int ps2fioAddSpaceToPartition(const char *device, const char *partition, int size,
                                     int option);
extern int ps2fioRemovePartition(const char *device, const char *partition);
extern int ps2fioFormatPartition(const char *device, const char *partition, int option, int flags);
extern int ps2fioMountPartition(const char *device, const char *partition, const char *mount,
                                const char *path, int flags);
extern int ps2fioUmountPartition(const char *device);
extern int ps2fioGetFreeSpaceInMount(const char *device, int *free_space, int *total_space);
extern int ps2fioOpenPartition(const char *device, const char *partition, const char *mount,
                               int flags);
extern int ps2fioReadPartition(unsigned int fd, void *buffer, int size);
extern int ps2fioLseekPartition(unsigned int fd, int offset, int whence);
extern int ps2fioWritePartition(unsigned int fd, void *buffer, int size);
extern int ps2fioClosePartition(unsigned int fd);
extern int ps2fioBuildFilesystem(const char *device, const char *path, int capacity);
extern int ps2fioFreeFilesystem(const char *device);
extern int ps2fioLoadModule(const char *path, int arglen, const char *arguments);
extern int ps2fioLoadStartModule(const char *path, int arglen, const char *arguments, int *result);
extern int ps2fioRebootIop(const char *image);
extern int ps2fioLoadExec(const char *path, int count, char **arguments);
extern int ps2fioCopyDir(const char *source, const char *destination, void *buffer, int size);
extern int ps2fioCopyFile(const char *source, const char *directory, void *buffer, int size);
extern int ps2fioReadFileToBuffer(const char *path, void *buffer, int size);
extern int ps2fioWriteFileFromBuffer(const char *path, void *buffer, int size);
extern int ps2fioVerifyDir(const char *left, const char *right);
extern int ps2fioFileCompare(const char *left, const char *right, char *buffer, int size);

void func_01EBD308(void *argument)
{
    FileRequest *request = argument;
    long result = 0;

    for (;;) {
        if (WaitSema(ps2fio_sema) < 0)
            ExitDeleteThread();
        switch (request->command) {
        case 0:
            break;
        case 1:
            result = ps2fioInitializeDevice(request->path, request->second_path);
            break;
        case 2:
            result = ps2fioShutdownDevice(request->path);
            break;
        case 3:
            result = ps2fioGetDeviceStatus(request->path, (void *)request->argument[0]);
            break;
        case 4:
            result = ps2fioOpen(request->path, request->argument[0], request->argument[1]);
            break;
        case 5:
            result = ps2fioRead(request->argument[0], (void *)request->argument[1],
                                request->argument[2]);
            break;
        case 6:
            result = ps2fioLseek(request->argument[0], request->offset, request->argument[1]);
            break;
        case 7:
            result = ps2fioWrite(request->argument[0], (void *)request->argument[1],
                                 request->argument[2]);
            break;
        case 8:
            result = ps2fioClose(request->argument[0]);
            break;
        case 9:
            result = ps2fioDopen(request->path);
            break;
        case 10:
            result = ps2fioDread(request->argument[0], (void *)request->argument[1],
                                 request->argument[2]);
            break;
        case 11:
            result = ps2fioDclose(request->argument[0]);
            break;
        case 12:
            result = ps2fioGetStat(request->path, (void *)request->argument[0]);
            break;
        case 13:
            result = ps2fioChStat(request->path, (void *)request->argument[0],
                                  request->argument[1]);
            break;
        case 14:
            result = ps2fioRename(request->path, request->second_path);
            break;
        case 15:
            result = ps2fioRemoveDir(request->path);
            break;
        case 16:
            result = ps2fioRemoveFile(request->path);
            break;
        case 17:
            result = ps2fioMkdir(request->path, request->argument[0]);
            break;
        case 18:
            result = ps2fioFormatDevice(request->path);
            break;
        case 19:
            result = ps2fioUnformatDevice(request->path);
            break;
        case 20:
            result = ps2fioFlush(request->argument[0]);
            break;
        case 21:
            result = ps2fioSync(request->path);
            break;
        case 22:
            result = ps2fioCreatePartition(request->path, request->partition, request->mount,
                                           request->argument[0], request->argument[1]);
            break;
        case 23:
            result = ps2fioAddSpaceToPartition(request->path, request->partition,
                                               request->argument[0], request->argument[1]);
            break;
        case 24:
            result = ps2fioRemovePartition(request->path, request->partition);
            break;
        case 25:
            result = ps2fioFormatPartition(request->path, request->partition,
                                           request->argument[0], request->argument[1]);
            break;
        case 26:
            result = ps2fioMountPartition(request->path, request->partition, request->mount,
                                          request->second_path, request->argument[0]);
            break;
        case 27:
            result = ps2fioUmountPartition(request->path);
            break;
        case 28:
            ps2fioGetFreeSpaceInMount(request->path, (int *)request->argument[0],
                                      (int *)request->argument[1]);
            result = 0;
            break;
        case 29:
            result = ps2fioOpenPartition(request->path, request->partition, request->mount,
                                         request->argument[0]);
            break;
        case 31:
            result = ps2fioReadPartition(request->argument[0], (void *)request->argument[1],
                                         request->argument[2]);
            break;
        case 33:
            result = ps2fioLseekPartition(request->argument[0], request->argument[1],
                                          request->argument[2]);
            break;
        case 32:
            result = ps2fioWritePartition(request->argument[0], (void *)request->argument[1],
                                          request->argument[2]);
            break;
        case 30:
            result = ps2fioClosePartition(request->argument[0]);
            break;
        case 34:
            result = ps2fioBuildFilesystem(request->path, request->second_path,
                                           request->argument[0]);
            break;
        case 35:
            result = ps2fioFreeFilesystem(request->path);
            break;
        case 36:
            result = ps2fioLoadModule(request->path, request->argument[0], request->second_path);
            break;
        case 37:
            result = ps2fioLoadStartModule(request->path, request->argument[0],
                                           request->second_path, (int *)request->argument[1]);
            break;
        case 38:
            result = ps2fioRebootIop(request->path);
            break;
        case 39:
            result = ps2fioLoadExec(request->path, request->argument[0],
                                    (char **)request->argument[1]);
            break;
        case 40:
            result = ps2fioCopyDir(request->path, request->second_path,
                                   (void *)request->argument[0], request->argument[1]);
            break;
        case 41:
            result = ps2fioCopyFile(request->path, request->second_path,
                                    (void *)request->argument[0], request->argument[1]);
            break;
        case 42:
            result = ps2fioReadFileToBuffer(request->path, (void *)request->argument[0],
                                            request->argument[1]);
            break;
        case 43:
            result = ps2fioWriteFileFromBuffer(request->path, (void *)request->argument[0],
                                               request->argument[1]);
            break;
        case 44:
            result = ps2fioVerifyDir(request->path, request->second_path);
            break;
        case 45:
            result = ps2fioFileCompare(request->path, request->second_path,
                                       (char *)request->argument[0], request->argument[1]);
            break;
        }
        request->result = result;
        request->finished_command = request->command;
        request->command = 0;
        SignalSema(D_01FD4C70[0]);
    }
}

extern unsigned char CLEANUP_FLAG;
extern unsigned char REQUEST_ACTIVE;
extern unsigned char CLOSE_PENDING;
extern char REQUEST_DESCRIPTOR[];
extern void CANCEL_REQUEST(void);
extern int CLOSE_REQUEST(int handle);

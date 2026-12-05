/* FRONTEND:0x01F460 -- validates and opens a packed resource.
 * Returns the header address when valid, or zero when validation fails. */
extern void *memset(void *p, int c, unsigned int n);

typedef struct {
    int w0;
    unsigned int flags;
    int w8;
    unsigned int wC;
    int tab[1];
} Hdr;

typedef struct {
    Hdr *hdr;
    unsigned int count;
    int w8;
} Desc;

extern int VALIDATE_RESOURCE_HEADER(void *p);
extern int CHECK_RESOURCE_RELOCATION(void *p);

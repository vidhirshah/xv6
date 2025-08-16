struct file {
  enum { FD_NONE, FD_PIPE, FD_INODE } type;
  int ref; // reference count
  char readable;
  char writable;
  struct pipe *pipe;
  struct inode *ip;
  uint off;
};


// in-memory copy of an inode
struct inode {
  uint dev;           // Device number
  uint inum;          // Inode number
  int ref;            // Reference count
  struct sleeplock lock; // protects everything below here
  int valid;          // inode has been read from disk? I_BUSY , I_VALID

  struct filesystem_type *fs_t ;
  struct inode_operations *iops ; // Specific inode operations
  void * i_private ; // Filesystem - dependent information , pointer to on disk inode

  // should be taken from dinode
  short type;         // copy of disk inode
  short major;
  short minor;
  short nlink;
  uint size;
  uint addrs[NDIRECT+1];
};

// table mapping major device number to
// device functions
struct devsw {
  int (*read)(struct inode*, char*, int);
  int (*write)(struct inode*, char*, int);
};

extern struct devsw devsw[];

struct inode_operations{
  struct inode *(*dirlookup)(struct inode *dp, char *name, uint *poff);
  void (*iupdate)(struct inode *ip);
  void (*itrunc)(struct inode *ip);
  //void (* cleanup )( struct inode * ip );
  uint (*bmap)(struct inode *ip, uint bn);
  void (*ilock)(struct inode *ip);
  void (*iunlock)(struct inode *ip);
  void (*stati)(struct inode *ip, struct stat *st);
  int (*readi)(struct inode *ip, char *dst, uint off, uint n);
  int (*writei)(struct inode *ip, char *src, uint off, uint n);
  int (*dirlink)(struct inode *dp, char *name, uint inum);
  //int (*unlink)( struct inode * dp , uint off );
  int (*isdirempty)(struct inode *dp);
};

#define CONSOLE 1

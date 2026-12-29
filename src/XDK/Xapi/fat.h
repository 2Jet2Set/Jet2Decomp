/* JSRF Decompilation: XDK/Xapi/fat.h
The console's FAT volumes, as they are on the disk.
*/

#ifndef _FAT_
#define _FAT_

#define FAT_VOLUME_SIGNATURE   'XTAF'
#define FAT_VOLUME_NAME_LENGTH 32

typedef struct _FAT_VOLUME_METADATA {
    ULONG Signature;
    ULONG SerialNumber;
    ULONG SectorsPerCluster;
    ULONG RootDirFirstCluster;
    WCHAR VolumeName[FAT_VOLUME_NAME_LENGTH];
} FAT_VOLUME_METADATA, *PFAT_VOLUME_METADATA;

#define FAT_RESERVED_FAT_ENTRIES 1

#define FAT_CLUSTER16_RESERVED   0xfff0
#define FAT_CLUSTER16_MEDIA      0xfff8
#define FAT_CLUSTER16_LAST       0xffff
#define FAT_CLUSTER_MEDIA        0xfffffff8
#define FAT_CLUSTER_LAST         0xffffffff

typedef struct _DIRENT {
    UCHAR FileNameLength;
    UCHAR FileAttributes;
    UCHAR FileName[42];
    ULONG FirstCluster;
    ULONG FileSize;
    ULONG CreationTime;
    ULONG LastWriteTime;
    ULONG LastAccessTime;
} DIRENT, *PDIRENT;

#define FAT_DIRENT_NEVER_USED2   0xff

#endif

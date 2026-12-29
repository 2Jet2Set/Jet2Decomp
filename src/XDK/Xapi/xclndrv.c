// CompileFlags: /O1giy /Gz /Gy
/* XAPI xclndrv.c: recursive directory deletion (the !XAPILIBP part).
   xclndrv.c.
   Retail: ASSERT compiles to nothing. */
#include "fold_xclndrv.h"
#include "xapip.h"

// Address: 0x0014B234
// Status: matching
NTSTATUS NTAPI XapiNukeDirectoryFromHandle(
    HANDLE                      hDirectory,
    PFILE_DIRECTORY_INFORMATION DirectoryInfo)
{
    NTSTATUS Status;
    OBJECT_ATTRIBUTES Obja;
    IO_STATUS_BLOCK IoStatusBlock;
    OBJECT_STRING FileName;
    HANDLE hFile;
    BOOLEAN fFindFirst = TRUE;
    FILE_BASIC_INFORMATION BasicInfo;
    FILE_DISPOSITION_INFORMATION Disposition;

    do
    {
        Status = NtQueryDirectoryFile(
                    hDirectory,
                    NULL,
                    NULL,
                    NULL,
                    &IoStatusBlock,
                    DirectoryInfo,
                    sizeof(FILE_DIRECTORY_INFORMATION)+sizeof(char)*254,
                    FileDirectoryInformation,
                    NULL,
                    fFindFirst
                    );
        fFindFirst = FALSE;
        if (NT_SUCCESS(Status))
        {
            BOOLEAN fIsDirectory = (FILE_ATTRIBUTE_DIRECTORY&DirectoryInfo->FileAttributes) ? TRUE : FALSE;
            ACCESS_MASK accessMask = FILE_WRITE_ATTRIBUTES | DELETE | SYNCHRONIZE | (fIsDirectory ? FILE_LIST_DIRECTORY : 0);
            ULONG OpenOptions = FILE_OPEN_FOR_BACKUP_INTENT | (fIsDirectory ? FILE_DIRECTORY_FILE : FILE_NON_DIRECTORY_FILE);

            DirectoryInfo->FileName[DirectoryInfo->FileNameLength/sizeof(char)] = OBJECT_NULL;

            RtlInitObjectString(&FileName, DirectoryInfo->FileName);

            InitializeObjectAttributes(
                &Obja,
                &FileName,
                OBJ_CASE_INSENSITIVE,
                hDirectory,
                NULL
                );

            Status = NtOpenFile(
                        &hFile,
                        accessMask,
                        &Obja,
                        &IoStatusBlock,
                        FILE_SHARE_DELETE | FILE_SHARE_READ | FILE_SHARE_WRITE,
                        OpenOptions
                        );

            if(NT_SUCCESS(Status))
            {
                if(fIsDirectory)
                {
                    XapiNukeDirectoryFromHandle(hFile, DirectoryInfo);
                } else
                {
                    if(DirectoryInfo->FileAttributes&FILE_ATTRIBUTE_READONLY)
                    {
                        RtlZeroMemory(&BasicInfo,sizeof(BasicInfo));
                        BasicInfo.FileAttributes =
                            (DirectoryInfo->FileAttributes&FILE_ATTRIBUTE_VALID_SET_FLAGS)&
                            ~FILE_ATTRIBUTE_READONLY;
                        BasicInfo.FileAttributes |= FILE_ATTRIBUTE_NORMAL;

                        Status = NtSetInformationFile(
                                    hFile,
                                    &IoStatusBlock,
                                    &BasicInfo,
                                    sizeof(BasicInfo),
                                    FileBasicInformation
                                    );
                    }

                    if(NT_SUCCESS(Status))
                    {
                        Disposition.DeleteFile = TRUE;
                        Status = NtSetInformationFile(
                                    hFile,
                                    &IoStatusBlock,
                                    &Disposition,
                                    sizeof(Disposition),
                                    FileDispositionInformation
                                    );
                    }
                }
                NtClose(hFile);
            }
        }
    }while(NT_SUCCESS(Status));

    if(
        (STATUS_NO_MORE_FILES == Status) ||
        (STATUS_NO_SUCH_FILE == Status)
    )
    {
        RtlZeroMemory(&BasicInfo,sizeof(BasicInfo));
        BasicInfo.FileAttributes =
            (DirectoryInfo->FileAttributes&FILE_ATTRIBUTE_VALID_SET_FLAGS)&
            ~FILE_ATTRIBUTE_READONLY;
            BasicInfo.FileAttributes |= FILE_ATTRIBUTE_NORMAL;
        NtSetInformationFile(
            hDirectory,
            &IoStatusBlock,
            &BasicInfo,
            sizeof(BasicInfo),
            FileBasicInformation
            );

        Disposition.DeleteFile = TRUE;
        Status = NtSetInformationFile(
                        hDirectory,
                        &IoStatusBlock,
                        &Disposition,
                        sizeof(Disposition),
                        FileDispositionInformation
                        );
    }
    return Status;
}

// Address: 0x0014B3B1
// Symbol: _XapiNukeDirectory@4
// Status: matching
NTSTATUS NTAPI XapiNukeDirectory(POSTR pszPath)
{
    NTSTATUS Status;
    OBJECT_ATTRIBUTES Obja;
    IO_STATUS_BLOCK IoStatusBlock;
    OBJECT_STRING DirectoryName;
    HANDLE hDirectory;

    RtlInitObjectString(&DirectoryName, pszPath);
    InitializeObjectAttributes(
        &Obja,
        &DirectoryName,
        OBJ_CASE_INSENSITIVE,
        NULL,
        NULL
        );

    Status = NtOpenFile(
            &hDirectory,
            FILE_LIST_DIRECTORY | DELETE | FILE_WRITE_ATTRIBUTES | SYNCHRONIZE,
            &Obja,
            &IoStatusBlock,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            FILE_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT | FILE_OPEN_FOR_BACKUP_INTENT
            );

    if(NT_SUCCESS(Status))
    {
        struct {FILE_DIRECTORY_INFORMATION DirInfo;char Names[255];} Buffer;
        PFILE_DIRECTORY_INFORMATION DirectoryInfo = &Buffer.DirInfo;

        Status = XapiNukeDirectoryFromHandle(hDirectory, DirectoryInfo);

        NtClose(hDirectory);
    }
    return Status;
}

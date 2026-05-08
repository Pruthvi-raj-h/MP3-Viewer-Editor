#include "main.h"
#include <stdlib.h>

void read_frame_data(FILE *fp, char *dest, int size)
{
    char encoding;
    fread(&encoding, 1, 1, fp);          // skip encoding
    fread(dest, 1, size - 1, fp);
    dest[size - 1] = '\0';
}

void view_mp3(AudioMetadata *meta)
{
    char header[3];
    unsigned char size_bytes[4];

    meta->filePtr = fopen(meta->filePath, "rb");
    if (!meta->filePtr)
    {
        perror("File open failed");
        return;
    }

    fread(header, 1, 3, meta->filePtr);
    if (strncmp(header, "ID3", 3) != 0)
    {
        printf("Not an ID3v2 file\n");
        fclose(meta->filePtr);
        return;
    }

    fseek(meta->filePtr, 3, SEEK_CUR);      // version + flags
    fread(size_bytes, 1, 4, meta->filePtr); // tag size

    unsigned int tag_size = read_synchsafe(size_bytes);
    long tag_end = ftell(meta->filePtr) + tag_size;

    char frame_id[5];
    unsigned char frame_size_bytes[4];
    unsigned int frame_size;

    while (ftell(meta->filePtr) < tag_end)
    {
        fread(frame_id, 1, 4, meta->filePtr);
        frame_id[4] = '\0';

        fread(frame_size_bytes, 1, 4, meta->filePtr);
        frame_size = (frame_size_bytes[0] << 24)|(frame_size_bytes[1] << 16)|(frame_size_bytes[2] << 8)|frame_size_bytes[3];

        fseek(meta->filePtr, 2, SEEK_CUR); // flags

        if (frame_size == 0)
            break;

        if (strcmp(frame_id, "TIT2") == 0)
        {
            read_frame_data(meta->filePtr, meta->title, frame_size);
        }
        else if (strcmp(frame_id, "TPE1") == 0)
            {
                read_frame_data(meta->filePtr, meta->artist, frame_size);
            }
        else if (strcmp(frame_id, "TALB") == 0)
            {
                read_frame_data(meta->filePtr, meta->album, frame_size);
            }
        else if (strcmp(frame_id, "TYER") == 0 || strcmp(frame_id, "TDRC") == 0)
            {
                read_frame_data(meta->filePtr, meta->year, frame_size);
            }
        else if (strcmp(frame_id, "TCON") == 0)
            {
                read_frame_data(meta->filePtr, meta->genre, frame_size);
            }
        else if (strcmp(frame_id, "COMM") == 0)
        {
            char skip[4];
            fread(skip, 1, 4, meta->filePtr); // skip "eng\0"
            read_frame_data(meta->filePtr, meta->comment, frame_size - 4);
        }
        else
            fseek(meta->filePtr, frame_size, SEEK_CUR);
    }

    fclose(meta->filePtr);

    printf("-------------------------------------------------\n");
    printf("      MP3 TAG READER AND EDITOR FOR ID3v2\n");
    printf("-------------------------------------------------\n");
    printf("TITLE    : %s\n", meta->title);
    printf("ARTIST   : %s\n", meta->artist);
    printf("ALBUM    : %s\n", meta->album);
    printf("YEAR     : %s\n", meta->year);
    printf("GENRE    : %s\n", meta->genre);
    printf("COMMENT  : %s\n", meta->comment);
    printf("-------------------------------------------------\n");
}

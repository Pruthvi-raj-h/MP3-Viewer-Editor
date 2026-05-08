#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "main.h"

void edit_mp3(char *filename, char *frame_id, char *new_text)
{
    FILE *fp = fopen(filename, "rb");
    FILE *temp = fopen("temp.mp3", "wb");

    if (!fp || !temp)
    {
        perror("File open error");
        return;
    }

    unsigned char header[10];

    /* Copy ID3 header */
    if (fread(header, 1, 10, fp) != 10)
    {
        printf("Failed to read ID3 header\n");
        fclose(fp);
        fclose(temp);
        return;
    }
    fwrite(header, 1, 10, temp);

    /* Read tag size (synchsafe) */
    unsigned int tag_size = read_synchsafe(&header[6]);

    long tag_start = ftell(fp);
    long tag_end   = tag_start + tag_size;

    while (ftell(fp) < tag_end)
    {
        char id[5] = {0};
        unsigned char size_bytes[4];
        unsigned char flags[2];
        unsigned int frame_size;

        /* Read frame ID */
        if (fread(id, 1, 4, fp) != 4)
            break;

        /* Padding reached */
        if (id[0] == '\0')
            break;

        /* Read frame size and flags */
        fread(size_bytes, 1, 4, fp);
        fread(flags, 1, 2, fp);

        frame_size =
            (size_bytes[0] << 24) |(size_bytes[1] << 16) |(size_bytes[2] << 8)  |size_bytes[3];

        if (frame_size == 0)
            break;

        if (strcmp(id, frame_id) == 0)
        {
            unsigned int new_size;

            if (strcmp(frame_id, "COMM") == 0)
                new_size = strlen(new_text) + 5;   // encoding + eng + 0
            else
                new_size = strlen(new_text) + 1;   // encoding

            unsigned char new_size_bytes[4] = {
                (new_size >> 24) & 0xFF,
                (new_size >> 16) & 0xFF,
                (new_size >> 8)  & 0xFF,
                 new_size & 0xFF
            };

            /* Write updated frame header */
            fwrite(id, 1, 4, temp);
            fwrite(new_size_bytes, 1, 4, temp);
            fwrite(flags, 1, 2, temp);

            /* Write frame data */
            fputc(0x00, temp);  // encoding

            if (strcmp(frame_id, "COMM") == 0)
            {
                fwrite("eng", 1, 3, temp);
                fputc(0x00, temp);
            }

            fwrite(new_text, 1, strlen(new_text), temp);

            /* Skip old frame data */
            fseek(fp, frame_size, SEEK_CUR);
        }
        else
        {
            /* Copy frame as-is */
            fwrite(id, 1, 4, temp);
            fwrite(size_bytes, 1, 4, temp);
            fwrite(flags, 1, 2, temp);

            char *data = malloc(frame_size);
            if (!data)
                break;

            fread(data, 1, frame_size, fp);
            fwrite(data, 1, frame_size, temp);
            free(data);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(filename);
    rename("temp.mp3", filename);

    printf("------------SELECTED EDIT OPTION---------------------------\n\n");

    if (strcmp(frame_id, "TIT2") == 0)
        printf("------------CHANGE THE TITLE-------------------------------\n\n");
    else if (strcmp(frame_id, "TPE1") == 0)
        printf("------------CHANGE THE ARTIST------------------------------\n\n");
    else if (strcmp(frame_id, "TALB") == 0)
        printf("------------CHANGE THE ALBUM-------------------------------\n\n");
    else if (strcmp(frame_id, "TYER") == 0)
        printf("------------CHANGE THE YEAR--------------------------------\n\n");
    else if (strcmp(frame_id, "TCON") == 0)
        printf("------------CHANGE THE GENRE-------------------------------\n\n");
    else if (strcmp(frame_id, "COMM") == 0)
        printf("------------CHANGE THE COMMENT-----------------------------\n\n");

    /* Print updated value */
    if (strcmp(frame_id, "TIT2") == 0)
        printf("TITLE  : %s\n\n", new_text);
    else if (strcmp(frame_id, "TPE1") == 0)
        printf("ARTIST : %s\n\n", new_text);
    else if (strcmp(frame_id, "TALB") == 0)
        printf("ALBUM  : %s\n\n", new_text);
    else if (strcmp(frame_id, "TYER") == 0)
        printf("YEAR   : %s\n\n", new_text);
    else if (strcmp(frame_id, "TCON") == 0)
        printf("GENRE  : %s\n\n", new_text);
    else if (strcmp(frame_id, "COMM") == 0)
        printf("COMMENT: %s\n\n", new_text);

    printf("------------CHANGED SUCCESSFULLY---------------------------\n");

}

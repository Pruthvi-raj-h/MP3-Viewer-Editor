#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "main.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Usage:\n");
        printf("./a.out -v <mp3file>\n");
        printf("./a.out -e -t/-a/-A/-y/-m/-c <text> <mp3file>\n");
        printf("./a.out --help\n");
        return 1;
    }

    type mode = Mode_Help;

    if (strcmp(argv[1], "--help") == 0)
        mode = Mode_Help;
    else if (strcmp(argv[1], "-v") == 0)
        mode = Mode_View;
    else if (strcmp(argv[1], "-e") == 0)
        mode = Mode_Edit;
    else
    {
        printf("Invalid option\n");
        return 1;
    }

    switch (mode)
    {
        case Mode_Help:
            printf("YOU ARE CHOOSING HELP\n");
            printf("--------------------------------------\n");
            printf("-------MP3 TAG READER AND EDITOR------\n");
            printf("--------------------------------------\n");
            printf("To View :\n");
            printf("CLR => ./a.out  -v  filename\n");
            printf("To Edit :\n");
            printf("CLR => ./a.out  -e  -t/-a/-A/-m/-y/-c\n");
            printf("  -t           : Edit TITLE tag\n");
            printf("  -a           : Edit ARTIST tag\n");
            printf("  -A           : Edit ALBUM tag\n");
            printf("  -y           : Edit YEAR tag\n");
            printf("  -g           : Edit GENRE tag\n");
            printf("  -c           : Edit COMMENT tag\n");
            break;

        case Mode_View:
        {
            if (argc != 3)
            {
                printf("Usage: ./a.out -v <mp3file>\n");
                return 1;
            }

            AudioMetadata meta = {0};
            strncpy(meta.filePath, argv[2], sizeof(meta.filePath) - 1);
            view_mp3(&meta);
            break;
        }

        case Mode_Edit:
        {
            if (argc < 5)
            {
                printf("Usage: ./a.out -e -t/-a/-A/-y/-m/-c <text> <mp3file>\n");
                return 1;
            }

            char *option = argv[2];
            char *text   = argv[3];
            char *file   = argv[4];

            if      (strcmp(option, "-t") == 0) 
            {
                edit_mp3(file, "TIT2", text);
            }
            else if (strcmp(option, "-a") == 0) 
            {
                edit_mp3(file, "TPE1", text);
            }
            else if (strcmp(option, "-A") == 0) 
            {
                edit_mp3(file, "TALB", text);
            }
            else if (strcmp(option, "-y") == 0) 
            {
                edit_mp3(file, "TYER", text);
            }
            else if (strcmp(option, "-m") == 0) 
            {
                edit_mp3(file, "TCON", text);
            }
            else if (strcmp(option, "-c") == 0) 
            {
                edit_mp3(file, "COMM", text);
            }
            else printf("Invalid edit option\n");

            break;
        }
    }

    return 0;
}

#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <string.h>

/* Mode definitions */
typedef enum{
    Mode_Help,
    Mode_View,
    Mode_Edit
} type;

/* Audio metadata structure */
typedef struct{
    char filePath[256];
    FILE *filePtr;
    char title[100];
    char artist[100];
    char album[100];
    char year[10];
    char genre[50];
    char comment[256];
} AudioMetadata;

/* Function prototypes */
void view_mp3(AudioMetadata *meta);
void edit_mp3(char *filename, char *frame_id, char *new_text);
unsigned int read_synchsafe(unsigned char size[4]);

#endif

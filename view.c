#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "view.h"

Status do_view(char *filename)
{
    char *ext = strrchr(filename, '.');             //check if the file has an extension and if it is .mp3
    if (!ext || strcmp(ext, ".mp3") != 0)           //if extension is not mp.3
    {
        printf("Error: File is not an MP3 file\n");     //print error message
        return e_failure;
    }

    FILE *fptr = fopen(filename, "rb");             //open the song file
    if (!fptr)                                      //if file is not proper
    {
        printf("File open error\n");                //if not, print error message
        return e_failure;
    }

    fseek(fptr, 10, SEEK_SET);                      //skip 10 bytes of header

    for (int i = 0; i < 6; i++)                     //loop to read the tags and print them
    {
        char tag[5] = {0};                          //variable to store tag ID
        unsigned char size_bytes[4];                //variable to store size of the tag data
        int size;
        if (fread(tag, 4, 1, fptr) != 1)            //read tag ID
        {
            break;
        }
        tag[4] = '\0';                              //null terminate the tag ID

        if (fread(size_bytes, 4, 1, fptr) != 1)     //read size of the tag data
        {
            break;
        }
        size = (size_bytes[0] << 24) | (size_bytes[1] << 16) | (size_bytes[2] << 8) | size_bytes[3];        //convert size from B.E to L.E
        if (size <= 0)      //if size is invalid
        {
            break;
        }

        fseek(fptr, 2, SEEK_CUR);       //skip 2 bytes of flags
        char *data = malloc(size + 1);  //variable to store tag data, +1 for null terminator
        if (!data)                  //if memory allocation fails
        {
            fclose(fptr);
            return e_failure;       //print error message and return failure
        }

        if (fread(data, size, 1, fptr) != 1)    //read tag data
        {
            free(data);
            break;
        }
        char *text = data + 1;      //skip the first byte and null terminate.
        text[size - 1] = '\0'; 
        char *pos = strchr(text, '[');      //remove any trailing spaces or dashes from the tag data
        if (pos)
        {
            if (pos > text && *(pos - 1) == ' ')
            {
                *(pos - 1) = '\0';
            }
            else
            {
                *pos = '\0';
            }
        }

        int len = strlen(text);             //remove trailing dash if it exists
        if (len > 0 && text[len - 1] == '-')
        {
            text[len - 1] = '\0';
        }
        if (strcmp(tag, "TIT2") == 0)       //check if the tag is title and print it
        {
            printf("Title   : %s\n", text);
        }   
        else if (strcmp(tag, "TPE1") == 0)      //check if the tag is artist and print it
        {
            printf("Artist  : %s\n", text);
        }
        else if (strcmp(tag, "TALB") == 0)      //check if the tag is album and print it
        {    
            printf("Album   : %s\n", text);
        }
        else if (strcmp(tag, "TYER") == 0)      //check if the tag is year and print it
        {
            printf("Year    : %s\n", text);
        }
        else if (strcmp(tag, "TCON") == 0)      //check if the tag is genre and print it
        {
            printf("Genre   : %s\n", text);
        }
        else if (strcmp(tag, "COMM") == 0)          //check if the tag is comment and print it
        {
            printf("Comment : %s\n", text);
        }
        free(data);                             //free the allocated memory for tag data
    }

    fclose(fptr);               //close the file pointer
    return e_success;           //return success after printing all the tags.
}
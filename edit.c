#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "edit.h"

void swap_endian_32(unsigned int *value)                        //function to swap the endianness of a 32-bit integer
{
    unsigned char *ptr = (unsigned char *)value;
    unsigned char temp;
    temp = ptr[0];
    ptr[0] = ptr[3];
    ptr[3] = temp;
    temp = ptr[1];
    ptr[1] = ptr[2];
    ptr[2] = temp;
}
// Function to edit the specified tag with new data in the MP3 file
Status do_edit(char *user_tag, char *new_data, char *filename)      
{
    char *ext = strrchr(filename, '.');         //check if the file has an extension and if it is .mp3
    if (!ext || strcmp(ext, ".mp3") != 0)       //if extension is not mp.3
    {
        printf("Error: Not an MP3 file\n");     //print error message
        return e_failure;
    }

    FILE *fptr = fopen(filename, "rb");         //open the song file for reading
    if (!fptr)
    {
        printf("Error: Unable to open file\n");     //print error message if file cannot be opened
        return e_failure;
    }

    FILE *ftemp = fopen(TEMP_FILE, "wb");           //open a temporary file for writing the edited data
    if (!ftemp)
    {
        fclose(fptr);
        printf("Error: Unable to open temp file\n");        //print error message if temp file cannot be opened
        return e_failure;
    }

    unsigned char header[10];       //variable to store the ID3 header of the mp3 file
    fread(header, 10, 1, fptr);     //read the header from the original file and write it to the temporary file
    fwrite(header, 10, 1, ftemp);   //check if the file has ID3 tag

    unsigned char tag[5];           //variable to store the tag ID
    unsigned int size;              //variable to store the size of the tag data
    unsigned char flag[2];          //variable to store the flags of the tag
    int found = 0;                  //variable to check if the specified tag is found in the file or not

    while (1)                       //loop to read tags
    {
        if (fread(tag, 4, 1, fptr) != 1)        //read the tag ID. If it fails, break the loop
        {
            break;
        }
        tag[4] = '\0';          //null terminate the tag ID for comparison

        if (fread(&size, 4, 1, fptr) != 1)  
        {
            break;
        }

        swap_endian_32(&size);   //convert size from big endian to host endianness
        if (size <= 0)
        {
            break;
        }
        if (fread(flag, 2, 1, fptr) != 1)       //read the flags of the tag. 
        {
            break;
        }
        unsigned char *data = malloc(size);     //allocate memory to store the tag data
        if (!data)
        {
            fclose(fptr);
            fclose(ftemp);
            return e_failure;
        }

        if (fread(data, size, 1, fptr) != 1)        //read the tag data. 
        {
            printf("Error: Failed to read frame data\n");
            free(data);
            fclose(fptr);
            fclose(ftemp);
            return e_failure;
        }

        if (strcmp((char *)tag, user_tag) == 0)     //check if the current tag matches the user specified tag for editing
        {
            found = 1;  
            fwrite(tag, 4, 1, ftemp);       //write the tag ID to the temporary file
            unsigned int new_size = strlen(new_data) + 1;           //calculate new size of the tag data after editing

            swap_endian_32(&new_size);          //convert new size to big endian format for writing to the file
            fwrite(&new_size, 4, 1, ftemp);     //write the new size to the temporary file
            fwrite(flag, 2, 1, ftemp);      //write the flags to the temporary file
            unsigned char encoding = 0x00;      //set encoding to (0x00) for the new tag data
            fwrite(&encoding, 1, 1, ftemp);         //write the encoding byte to the temporary file
            fwrite(new_data, strlen(new_data), 1, ftemp);       //write the new tag data to the temporary file
            free(data);
            break;
        }
        else
        {
            unsigned int temp_size = size;      //store the original size of the tag data for writing to the temporary file
            swap_endian_32(&temp_size);         //convert the size back to big endian format for writing to the file

            fwrite(tag, 4, 1, ftemp);       //write the original tag ID, size, flags, and data to the temporary file without modification
            fwrite(&temp_size, 4, 1, ftemp);        //write the original size to the temporary file
            fwrite(flag, 2, 1, ftemp);              //write the original flags to the temporary file
            fwrite(data, size, 1, ftemp);           //write the original tag data to the temporary file

            free(data);
        }
    }

    unsigned char buffer[1024];         //buffer to store the remaining data of the mp3 file.
    size_t bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), fptr)) > 0)        //read the remaining data.
    {
        fwrite(buffer, 1, bytes, ftemp);            //write the remaining data to the temporary file without modification
    }
    fclose(fptr);
    fclose(ftemp);
    if (!found)         //check if the specified tag was not found in the file
    {
        remove(TEMP_FILE);
        printf("Tag not found\n");
        return e_failure;
    }
    remove(filename);       //remove the original file after editing is done
    if (rename(TEMP_FILE, filename) != 0)       //replace the original file with the temporary file.
    {
        printf("Error replacing file\n");
        return e_failure;
    }
    printf("Editing successfully done\n");
    return e_success;
}
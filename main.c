/*
DOCUMENTATION:
Name: Shashank HR
Date: 25-02-2026
Description: 
This project is an MP3 Tag Editor developed in C to read and modify metadata of MP3 files. 
It extracts ID3v2.3 tag information like title, artist, album, and year from the file.
The program allows editing specific tag fields and updates them safely using a temporary file.
It uses proper endian conversion to correctly handle frame sizes stored in the MP3 file.
Sample Input: ./a.out -h [For help]
              ./a.out -v song.mp3 [To view tags]
              ./a.out -e <tag> <new_data> song.mp3 [To edit title tag]
*/

#include <stdio.h>
#include <string.h>
#include "types.h"
#include "view.h"
#include "edit.h"   
/*
Help Menu
Usage:
./a.out -v <file.mp3>  : View tags of the specified MP3 file
./a.out -e <tag> <new_data> <file.mp3> : Edit the specified tag with new data in the MP3 file
Supported tags: -t (Title), -a (Artist), -A (Album), -y (Year), -g (Genre), -c (Comment)
*/
void print_help()
{
    printf("./a.out -v <file.mp3>\n");

    printf("./a.out -e <tag> <new_data> <file.mp3>\n\n");

    printf("Supported tags:\n");
    printf("-t  Title\n");
    printf("-a  Artist\n");
    printf("-A  Album\n");
    printf("-y  Year\n");
    printf("-g  Genre\n");
    printf("-c  Comment\n");
}

//Function to check the operation type based on command line arguments
OperationType check_operation_type(char *arg) 
{
    if (strcmp(arg, "-v") == 0)             //check if the argument is for view operation
    {
        return e_view;
    }
    else if (strcmp(arg, "-e") == 0)        //check if the argument is for edit operation
    {
        return e_edit;
    }
    else if (strcmp(arg, "-h") == 0)        //check if the argument is for help operation
    {
        return e_help;
    }
    else                                   //check if the argument is unsupported
    {
        return e_unsupported;
    }
}

int main(int argc, char *argv[])            
{
    if (argc < 2)                   //check if the number of arguments is less than 2
    {
        print_help();               //print the help menu if no arguments are provided    
        return e_failure;
    }
    OperationType op = check_operation_type(argv[1]);           //check the operation type based on the first argument

    if (op == e_view)                                           //check if the operation type is view
    {
        if (argc != 3)                                          //check for the arguments
        {
            printf("Required: ./a.out -v <file.mp3>\n");        
            return e_failure;
        }
        return do_view(argv[2]);                                //call the view function.     
    }
    else if (op == e_edit)                                      //check if the operation type is edit
    {
        if (argc < 5)
        {
            printf("Required: ./a.out -e -t/-a/-A/-y/-g/-c <new_data> <file.mp3>\n");
            return e_failure;
        }

        char frame_id[5];                                       //varialbe to store ID based on tag to be edited
        if (strcmp(argv[2], "-t") == 0)                         //check if tag is title
        {
            strcpy(frame_id, "TIT2");                          
        }
        else if (strcmp(argv[2], "-a") == 0)                    //check if tag is artist
        {
            strcpy(frame_id, "TPE1");
        }
        else if (strcmp(argv[2], "-A") == 0)                    //check if tag is album
        {
            strcpy(frame_id, "TALB");
        }
        else if (strcmp(argv[2], "-y") == 0)                    //check if tag is year
        {
            strcpy(frame_id, "TYER");
        }
        else if (strcmp(argv[2], "-g") == 0)                    //check if tag is genre
        {
            strcpy(frame_id, "TCON");
        }
        else if (strcmp(argv[2], "-c") == 0)                    //check if tag is comment
        {
            strcpy(frame_id, "COMM");
        }
        else
        {
            printf("Tag not supported\n");                     //check if the tag is unsupported
            return e_failure;
        }

        char *filename = argv[argc - 1];                      //variable to store filename
        char new_data[1024] = {0};                            //variable for new data to be written to the tag
        for (int i = 3; i < argc - 1; i++)                    //loop for new data if it as spaces 
        {
            strcat(new_data, argv[i]);                        
            if (i != argc - 2)
            strcat(new_data, " ");
        }
        return do_edit(frame_id, new_data, filename);           //call the edit function
    }
    else if (op == e_help)                                      //check if the operation type is help
    {
        print_help();
        return e_success;
    }
    else                                                        //check if the operation type is unsupported
    {
        printf("Operation not supported\n");
        print_help();
        return e_failure;
    }
}
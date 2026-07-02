#ifndef EDIT_H
#define EDIT_H
#include "types.h"
#define TEMP_FILE "temp.mp3"        //temporary file used for editing

Status do_edit(char *user_tag, char *new_data, char *filename);     //function prototype for editing the tags of the mp3 file
void int_to_be(int size, unsigned char *bytes);                     //function prototype for converting integer to big endian byte array
int be_to_int(unsigned char *bytes);                            //function prototype for converting big endian byte array to integer

#endif
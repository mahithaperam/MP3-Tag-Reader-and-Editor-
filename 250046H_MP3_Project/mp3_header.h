#ifndef MP3_HEADER_H
#define MP3_HEADER_H

#include <stdio.h>
#include <string.h>

#define VIEW 	1                //Macros defined constants or reusable code fragments
#define EDIT 	2


struct MP3                       //Structure which contains the variables used in view and edit function.
{
    char *mp3_filename;          //Character array for mp3 file.
    FILE *org_mp3_fptr;          //File pointer for original mp3 file.
    FILE *dup_mp3_fptr;          //File pointer for duplicate mp3 file (used in edit function).
    char given_tag[5];           //Character array to store the tag given by the user in CLA to compare it with the ID3 tags.
};

int validate_cla(int argc, char *argv[], struct MP3 *mp3);     //Function to validate the CLAs.
void view(struct MP3 *mp3);                                    //Function to perform viewing operation.
void edit(struct MP3 *mp3,char *new_name);                     //Function to perform editing operation.
void toggle_endianess(struct MP3 *mp3, int *size);             //Function to convert BES to LES.???????????????????
//void print_tag_data(FILE * org_mp3_fptr);
void tag_to_name(char *);                                      //Function to trace the name for a particular TAG (used in view func.).
void remaining_data(struct MP3 *mp3);                          /*Function to copy the remaining data from the original file to
                                                                duplicate file.(used in edit).*/

#endif

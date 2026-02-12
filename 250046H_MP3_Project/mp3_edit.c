#include "mp3_header.h"
#include<string.h>

void edit(struct MP3 *mp3,char *new_name)
{
    //char * temp_mp3;
    mp3 -> dup_mp3_fptr = fopen("temp.mp3","w");                      //A duplicate file named temp.mp3 is opened in the write mode to write the data of the original file(sample.mp3).
    mp3 -> org_mp3_fptr = fopen(mp3 -> mp3_filename,"r");             //The original file is opened in the read mode. By reading this file we can write in the duplicate file parallelly.
    char header[10];                                                  //Character array is created to store header (ID3.......)
    fread(header,10,1,mp3->org_mp3_fptr);                             //The header is read form sample.mp3 file.
    fwrite(header,10,1,mp3->dup_mp3_fptr);                            //The same header is writtern in the temp.mp3 file.
    for(int i=0;i<6;i++)                                              //The loop iterate for 6 times because we have 6 tags(TIT2, TPE1, TALB, TYER, TCON, COMM)
    {
        char TAG[5] = {0};                                            //The TAG is stored with the 0 firstly.
        int frame_size;
        fread(TAG,4,1,mp3->org_mp3_fptr);                             //The TAG is read form sample.mp3 file.
        fwrite(TAG,4,1,mp3->dup_mp3_fptr);                            //The TAG is writtern in the temp.mp3 file.
        fread(&frame_size,sizeof(int),1,mp3->org_mp3_fptr);           //The frame size is read from the sample.mp3 file.
        if((strcmp(TAG,mp3->given_tag))!=0)                           //If tag is not found.
        {
            //fread(&frame_size,4,1,mp3 -> org_mp3_fptr);
            fwrite(&frame_size,4,1,mp3->dup_mp3_fptr);                //The frame size is writtern in the temp.mp3 file.
            toggle_endianess(mp3,&frame_size);                        //The data is toggled.
            char flag[3];
            fread(flag,3,1,mp3->org_mp3_fptr);                        //The bits after the name are read and are denoted as flag for our reference.
            fwrite(flag,3,1,mp3->dup_mp3_fptr);                       //The bits after the new name are writtern in the temp.mp3 file.
            for(int j=0;j<(frame_size-1);j++)                         //frame_size => Size of tag data. frame_size-1 => skipping the encoding byte. And reading writing the remaining frame data character by character.
            {
            char ch;
            fread(&ch,1,1,mp3->org_mp3_fptr);                         //Reading from sample.mp3 file.
            fwrite(&ch,1,1,mp3->dup_mp3_fptr);                        //Writtern in the temp.mp3 file.
            }
        }
        else                                                          //If tag is found.
        {
            //fread(&frame_size,4,1,mp3 -> org_mp3_fptr);
            int new_frame_size;
            new_frame_size = strlen(new_name)+1;                     //new_name is received from the void edit function(this function) which got passed as argv[3] while calling. Length of new_name is stored in new_frame_size.
            toggle_endianess(mp3,&new_frame_size);                   //new_name is toggled.
            toggle_endianess(mp3,&frame_size);                       //Previously present name is also toggled.
            fwrite(&new_frame_size,sizeof(int),1,mp3->dup_mp3_fptr); //The new_name is writtern in the temp.mp3 file.

            char flag[3];
            fread(flag,3,1,mp3->org_mp3_fptr);                       //The bits after the new name are read and are denoted as flag for our reference.
            fwrite(flag,3,1,mp3->dup_mp3_fptr);                      //The bits after the new name are writtern in the temp.mp3 file.

            fseek(mp3->org_mp3_fptr,(frame_size-1),SEEK_CUR);        //In the sample.mp3 file the old name is skipped.
            fwrite(new_name,strlen(new_name),1,mp3->dup_mp3_fptr);   //The new name is writtern in the temp.mp3 file.
            break;
        }
    }
    remaining_data(mp3);                        //Calling the remainig data function.
    remove(mp3->mp3_filename);                  //Removing the sample.mp3 file.
    rename("temp.mp3",mp3->mp3_filename);       //Renaming our duplicate file (temp.mp3) as sample.mp3
    fclose(mp3->org_mp3_fptr);
    fclose(mp3->dup_mp3_fptr);
}

void remaining_data(struct MP3 *mp3)                                 //Function for writing the remaining data after editing a particular tag.
{
    char ch;
    while(fread(&ch,1,1,mp3->org_mp3_fptr) == 1)                     //Every character from the sample.mp3 file is read. fread returns no.of characters read.Since we are reading only 1 character, the loop goes on and ends EOF(-1) is reached. OR while(!feof(org_mp3_fptr))
    {
        fwrite(&ch,1,1,mp3->dup_mp3_fptr);                           //Character by character is writtern in the temp.mp3 file.
    }
}


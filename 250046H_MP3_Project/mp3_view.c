#include "mp3_header.h"
#include<string.h>
void view(struct MP3 *mp3)
{
    mp3 -> org_mp3_fptr = fopen(mp3 -> mp3_filename,"r");            //The sample.mp3 file is opened in read mode. It's address is stored in the pointer org_mp3_fptr.
    if(mp3 -> org_mp3_fptr == NULL)                                  //If the address of the file is NULL then there is no such file to be opened.
    {
        printf("Unable to open the file\n");
        return;
    }
    fseek(mp3-> org_mp3_fptr,10,SEEK_CUR);                           //The offset shifts 10 positions and goes to 11th position. int fseek(FILE *stream, no.of steps to be moved, reference point);
    char TAG[5];                                   //For Tags.
        printf("-----------------------------SELECTED VIEW DETAILS---------------------------------\n\n");
        printf("-----------------------------------------------------------------------------------\n");
        printf("\t\t MG3 TAG READER AND EDITOR FOR ID3v2\t\t\n");
        printf("-----------------------------------------------------------------------------------\n");
    for(int i=0;i<6;i++)                                            //The loop iterate for 6 times because we have 6 tags(TIT2, TPE1, TALB, TYER, TCON, COMM)
    {
        TAG[4] = '\0';                                              //The last index of TAG gets stored with null character.
        fread(TAG,4,1,mp3 -> org_mp3_fptr);                         //Reading the TAG. size_t fread(void *[receiving address of any type], size of each member, no.of members, FILE *[file where the data to be scanned is present]);
        int frame_size;
        fread(&frame_size,sizeof(int),1,mp3 -> org_mp3_fptr);       //Frame size is read from the file.
        toggle_endianess(mp3,&frame_size);                          //The TAG is toggled. For toggling frame size is needed so found.
        fseek(mp3 -> org_mp3_fptr,3,SEEK_CUR);                      //The offset shifts 3 positions.
        tag_to_name(TAG);                                           //Function to print the name for a particular TAG.
        for(int j=0;j<(frame_size-1);j++)                           //frame_size => Size of tag data. frame_size-1 => skipping the encoding byte. And reading the remaining frame data character by character.
        {
            char ch;
            fread(&ch,1,1,mp3->org_mp3_fptr);                       //character by character is read and printed.
            printf("%c",ch);
        }
        printf("\n");
    }
    printf("-----------------------------------------------------------------------------------\n");
    printf("---------------------------DETAILS DISPLAYED SUCCESSFULLY--------------------------\n");
}

void tag_to_name(char *TAG)                                         //The TAG read is passed to this function.
{
    if(strcmp(TAG,"TIT2")==0)                                       //If TAG is TIT2 the strcmp gives 0 and goes inside the if statement.
    {
        printf("TITLE\t\t:\t");
    }
    else if(strcmp(TAG,"TPE1")==0)
    {
        printf("ARTIST\t\t:\t");
    }
    else if(strcmp(TAG,"TALB")==0)
    {
        printf("ALBUM\t\t:\t");
    }
    else if(strcmp(TAG,"TYER")==0)
    {
        printf("YEAR\t\t:\t");
    }
    else if(strcmp(TAG,"TCON")==0)
    {
        printf("MUSIC\t\t:\t");
    }
    else if(strcmp(TAG,"COMM")==0)
    {
        printf("COMMENT\t\t:\t");
    }

}
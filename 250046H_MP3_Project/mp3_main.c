/*NAME        : Mahitha Reddy Peram
  DATE        : 05/01/2026
  DESCRIPTION : The MP3 Tag Reader and Editor is a command-line based application developed in C that reads, displays, 
                and modifies ID3 metadata tags embedded in MP3 audio files.This project extensively uses file I/O operations 
                (fopen, fread, fwrite, fseek).*/

#include "mp3_header.h"                         //Including the header file

int main(int argc, char *argv[])               //The main function receives the command line arguments in the form of strings.
{
    /* structure variable declaration */
    struct MP3 mp3;

    int ret = validate_cla(argc,argv,&mp3);    //passing the CLA for validation, to a function and storing the return value in res.
    if(ret == VIEW)
    {
        view(&mp3);                            //The view function will be called, if ret value is VIEW(i.e., 1)
    }
    else if(ret == EDIT)
    {
        edit(&mp3,argv[3]);                   //The edit function will be called, if ret value is EDIT(i.e., 2)
        printf("Editing Done\n");
    }

    return 0;

}

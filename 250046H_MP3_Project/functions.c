#include "mp3_header.h"          //Including the header file.

int validate_cla(int argc, char *argv[], struct MP3 *mp3)        //Function to validate the CLA.
{
    if( argc == 1 )                                              //argc gives no.of CLAs. If there is only 1,means only ./a.out is present.
    {
	printf("------------------------------------------------------------------------------\n");
	printf("ERROR: ./a.out : INVALID ARGUMENTS\n");
	printf("USAGE : To view please pass like: ./a.out -v mp3filename\n");
	printf("To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n");
	printf("To get help pass like : ./a.out --help\n");
	printf("------------------------------------------------------------------------------\n");
	return 0;
    }

    if( (strcmp(argv[1], "--help") == 0) )                      //If the argv is --help then the following message is printed for the user to understand.
    {
	printf("------------------------------->HELP<-----------------------------------------\n");
	printf("1. -v -> to view mp3 file contents\n");
	printf("2. -e -> to edit mp3 file contents\n");
	printf("\t\t2.1. -t -> to edit song title\n");
	printf("\t\t2.2. -a -> to edit artist name\n");
	printf("\t\t2.3. -A -> to edit album name\n");
	printf("\t\t2.4. -y -> to edit year\n");
	printf("\t\t2.5. -m -> to edit content\n");
	printf("\t\t2.6. -c -> to edit comment\n");
	printf("------------------------------------------------------------------------------\n");
	return 0;
    }

    if(!strcmp(argv[1], "-v"))                                //If the 2nd CLA is -v then the user wants to view.If the comparision is true then strcmp returns 0,to go inside the if condition the '!' is used.
    {
		if(argc == 3)                                         //For view operation to work ther must be only three CLAs (./a.out -v sample.mp3).
		{
			char * res = strstr(argv[2],".mp3");              //The strstr string function is used to check if .mp3 is present in the 3rd CLA or not.
			if(res == NULL || strcmp(res,".mp3") != 0)        /*The strstr will return the NULL value if the needle(.mp3) is not present in the haystack(3rd CLA).
			                                                    OR res will have .mp3 it gets compared with .mp3 is present it gives 0,but we are checking for !=0 to printf invalid entry message */
			{
				printf("------------------------------------------------------------------------------\n");
				printf("Invalid at 3rd argument please enter valid entry\n");
				printf("3rd argument should have .mp3 file extensions\n");
				printf("------------------------------------------------------------------------------\n");
				return 0;
			}
			mp3 -> mp3_filename = argv[2];                    //The CLAs are according to (./a.out -v sample.mp3) which is valid, so passing the Sample.mp3 filename to mp3_filename structure variable.
			return VIEW;                                      //Returning VIEW from the validate_cla function, which is stored in ret and compared (int main).
		}
		else if(argc != 3)                                    //If the no. of CLAs are not 3 then error message is printed.
		{
			printf("------------------------------------------------------------------------------\n");
			printf("ERROR: ./a.out : INVALID ARGUMENTS\n");
			printf("USAGE : To view please pass like: ./a.out -v mp3filename\n");
			printf("To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n");
			printf("To get help pass like : ./a.out --help\n");
			printf("------------------------------------------------------------------------------\n");
			return 0;
		}
	}
	// Do the necessary validation

    if(!strcmp(argv[1], "-e"))                                //If the 2nd CLA is -e then the user wants to edit.If the comparision is true then strcmp returns 0,to go inside the if condition the '!' is used.
    {
		// Do the necessary validation
		if (argc !=5)                                        //For editing there should be 5 CLAs (./a.out -e Tag_option New_name filename).If not error message is given.
		{
			printf("--------------------------------------------------------------------------\n");
			printf("Invalid arguments for edit option\n");
			printf("To get help pass : ./a,out --help\n");
			printf("--------------------------------------------------------------------------\n");
			return 0;
		}
		else if(argc==5)                                    //If there are 5 CLAs.
		{
			/* If 3rd CLA is not -t,-a,-A,-y,-m,-c then error message is printed. */
			if(!(strcmp(argv[2], "-t") || strcmp(argv[2], "-a") || (strcmp(argv[2], "-A")) || (strcmp(argv[2], "-y")) || (strcmp(argv[2], "-C")) || (strcmp(argv[2], "-c"))))
			{
				printf("--------------------------------------------------------------------------\n");
				printf("Invalid argument please enter valid entry\n");
				printf("To get help pass : ./a,out --help\n");
				printf("--------------------------------------------------------------------------\n");
				return 0;
			}
			char * ret = strstr(argv[4],".mp3");       //The strstr string function is used to check if .mp3 is present in the 5th CLA or not.
			if(ret == NULL || strcmp(ret,".mp3")!=0)   /*The strstr will return the NULL value if the needle(.mp3) is not present in the haystack(5th CLA).
			                                             OR res will have .mp3 it gets compared with .mp3 is present it gives 0,but we are checking for !=0 to printf invalid entry message */

			{
				printf("--------------------------------------------------------------------------\n");
				printf("Invalid at 5th argument please enter valid entry\n");
				printf("5th argument should have .mp3 file extensions\n");
				printf("--------------------------------------------------------------------------\n");
				return 0;
			}
			if(!(strcmp(argv[2],"-t")))                //If argv[2] is -t,strcmp gives 0.To go inside the if statement we have taken '!'.
			{
				strcpy(mp3->given_tag,"TIT2");         //The given_tag (a structure variable) will have TIT2. -t -> edit title (TIT2).
				mp3->given_tag[4] = '\0';              //The last index of given_tag gets stored with null character, so that there won't be any problem during strcmp operation.
			}
			else if(!(strcmp(argv[2],"-a")))           //If argv[2] is -a,strcmp gives 0.To go inside the if statement we have taken '!'.
			{
				strcpy(mp3->given_tag,"TPE1");         //The given_tag (a structure variable) will have TPE1. -a -> edit Artist name (TPE1).
				mp3->given_tag[4] = '\0';              //The last index of given_tag gets stored with null character, so that there won't be any problem during strcmp operation.
			}
			else if(!(strcmp(argv[2],"-A")))
			{
				strcpy(mp3->given_tag,"TALB");         //The given_tag (a structure variable) will have TALB. -A -> edit Album name (TALB).
				mp3->given_tag[4] = '\0';
			}
			else if(!(strcmp(argv[2],"-y")))
			{
				strcpy(mp3->given_tag,"TYER");         //The given_tag (a structure variable) will have TYER. -y -> edit Artist name (TYER).
				mp3->given_tag[4] = '\0';
			}
			else if(!(strcmp(argv[2],"-m")))
			{
				strcpy(mp3->given_tag,"TCON");         //The given_tag (a structure variable) will have TCON. -m -> edit Content (TCON).
				mp3->given_tag[4] = '\0';
			}
			else if(!(strcmp(argv[2],"-c")))
			{
				strcpy(mp3->given_tag,"COMM");         //The given_tag (a structure variable) will have COMM. -c -> edit Comment (COMM).
				mp3->given_tag[4] = '\0';
			}
		}
		mp3 -> mp3_filename = argv[4];                 //The CLAs are according to (./a.out -e Tag_option New_name filename) which is valid, so passing the Sample.mp3 filename to mp3_filename structure variable.
		return EDIT;
	}
	printf("Invalid");
	return 0;
}


void toggle_endianess(struct MP3 *mp3, int *size)          //The file will have the data stored in the BES but while printing we want it in LES. So this function is put use.
{
	char * ptr;                                            //Character array to store the TAG of size 4+1(null character).
	char temp;                                             //Used while swapping.
	ptr = (char *)size;                                    //Size got type casted. To get 1 byte at a time,take a char * pointer,make the size of type int into char * and accessing one byte at a time.
	for(int i=0;i<2;i++)                                   //Since we have 4 bytes | 00 | 00 | 00 | 2F |, swapping for 2 times is enough.
	{
		temp = ptr[i];                                     //0th bit is stored in temp.
		ptr[i] = ptr[4-i-1];                               //0th bit gets the 3rd(index) bit value.
		ptr[4-i-1] = temp;                                 //3rd bit gets the 0th bit value.
	}                                                      //BES to LES is done. | 2F | 00 | 00 | 00 |.
	return;
}


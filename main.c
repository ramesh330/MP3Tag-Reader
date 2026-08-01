/*
 *Name : Ramesh Pandhare
 *Project : MP3TagReader
 *Date : 30/07/26
 *Description - A command-line utility for reading and editing ID3 metadata tags in MP3 audio files.
                The tool allows users to view and modify common audio file attributes like title,
                artist, album, year, genre, and comments.

                core implementation :

                - Big-endian to little-endian conversion for proper tag size reading

                - Binary file I/O operations for MP3 file integrity

                - Dynamic memory allocation for tag data handling
*/
#include<stdio.h>
#include"id3_reader.h"
#include"id3_writer.h"
#include<string.h>

OperationType check_operation(char *);
void display_help();

int main(int argc, char* argv[])
{
    // Checking argument count
    if(argc<2)
    {
        printf("Error : Invalid arguments\nUsage: ./a.out --help\n");
        return failure;
    }

    // Checking operation type by calling function
    OperationType op = check_operation(argv[1]);

    switch(op)
    {
    // View Opeation 
    case view :
        if(argc != 3)
        {
            printf("Error : Invalid arguments\nUsage: ./a.out --help\n");
            return failure;
        }

        // Structure daclaration
        ViewInfo viewInfo;

        // calling read_and_validate_view()
        if(read_and_validate_view(&viewInfo,argv[2]) == failure) return failure;

        //calling view_tags()
        if(view_tags(&viewInfo) == failure) return failure;    
        break;

    case edit :
    // Edit Operation
        if(argc != 5)
        {
            printf("Error : Invalid arguments\nUsage: ./a.out --help\n");
            return failure;
        }
        
        //Structure declaration
        EditInfo editInfo;

        // calling read_and_validate_edit()
        if(read_and_validate_edit(&editInfo,argv) == failure) return failure;

        // calling copy_header()
        if(copy_header(&editInfo) == failure) return failure;

        // calling edit_frame()
        if(edit_frame(&editInfo) == failure) return failure;

        // calling copy_remaining_data()
        if(copy_remaining_data(&editInfo) == failure) return failure;
        break;


    case help :
        display_help();
        break;

    default :
        printf("Error : Unsupported operation\n");
        return failure;
    }
}

void display_help()
{
    //display the required command lines for view and edit operation
    printf("## MP3 Tag Reader/Editor ##\nUsage - \n");
    printf("\nView : \n./a.out -v <mp3_filename>\n");
    printf("\nEdit : \n");
    printf("./a.out -e -t  %-10s <mp3_filename>\n","Title");
    printf("./a.out -e -a  %-10s <mp3_filename>\n","Artist");
    printf("./a.out -e -A  %-10s <mp3_filename>\n","Album");
    printf("./a.out -e -y  %-10s <mp3_filename>\n","Year");
    printf("./a.out -e -c  %-10s <mp3_filename>\n","Comment");
    printf("./a.out -e -g  %-10s <mp3_filename>\n","Genre");
    printf("\ndisplay help : --help\n");

}

OperationType check_operation(char *symbol)
{
    if(strcmp(symbol,"-v") == 0) return view;       //return view if argv[1] is -v
    if(strcmp(symbol,"-e") == 0) return edit;       //return edit if argv[1] is -e
    if(strcmp(symbol,"--help") == 0) return help;   //return help to display function
    return unsupported;
}
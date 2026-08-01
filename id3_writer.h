#ifndef ID3_WRITER_H
#define ID3_WRITER_H

#include<stdio.h>
#include"types.h"

/*Structure declaration*/

typedef struct 
{
    char *src_file;     //source mp3 file
    char *dest_file;    //temporary destination file

    FILE *fptr_src;     //source file pointer
    FILE *fptr_dest;    //destination file pointer

    char *new_data;     //new tag value
    char *frame_name;   //frame name to edit
    char *edit_option;  

}EditInfo;

/*Function Prototypes*/

Status read_and_validate_edit(EditInfo *editInfo,char **);

Status copy_header(EditInfo *);

void convert_big_to_little(int *);

Status edit_frame(EditInfo *);

Status copy_remaining_data(EditInfo *);

#endif
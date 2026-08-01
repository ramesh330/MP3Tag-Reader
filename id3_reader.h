#ifndef ID3_READER_H
#define ID3_READER_H

#include<stdio.h>
#include"types.h"

/*Structure declaration*/

typedef struct 
{
    char *fname;    // Source file name
    FILE *fptr;     // File pointer     
    int *size;

}ViewInfo;

/*Function Prototypes*/


Status read_and_validate_view(ViewInfo *, char *);

Status view_tags(ViewInfo *);

void convert_big_to_lit(int *);

Status read_frame(ViewInfo *,char *, char *);

#endif
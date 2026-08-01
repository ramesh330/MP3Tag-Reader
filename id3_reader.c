#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include"id3_reader.h"

Status read_and_validate_view(ViewInfo *viewInfo,char *file_name)
{
    // store the file name in structure variable
    viewInfo->fname = file_name;

    // open file pointer
    viewInfo->fptr = fopen(file_name,"rb");
    if(viewInfo->fptr == NULL)
    {
        printf("Error : No such file name \n");
        return failure;
    }  

    //Read the first 3 bytes and check whether it's contain ID3 or not
    char id[4];
    if(fread(id,1,3,viewInfo->fptr) != 3)
    {
        printf("Error : Unable to read file\n");
        fclose(viewInfo->fptr);
        return failure;
    }
    id[3]='\0';

    if(strcmp(id,"ID3") != 0)
    {
        printf("Error : This is not ID3 MP3 file\n");
        fclose(viewInfo->fptr);
        return failure;
    }

    //Read the next 2 bytes and check whether it's contain 03 or not
    u8 version[2];
    if(fread(version,1,2,viewInfo->fptr) != 2)
    {
        printf("Error : Unable to read file\n");
        fclose(viewInfo->fptr);
        return failure;
    }
    if(version[0] != 0x03 || version[1] != 0x00)
    {
        printf("Error : Unsupported 03 version\n");
        return failure;
    }

    return success;
}

void convert_big_to_lit(int *size)
{
    // typecast the integer pointer to a byte pointer to access individual bytes
    u8 *bytes = (u8 *)size;

    // Swapping the first byte with the last and the second with the third
    for (int i = 0; i < 2; i++)
    {
        u8 temp = bytes[i];
        bytes[i] = bytes[3 - i];
        bytes[3 - i] = temp;
    }
}

Status read_frame(ViewInfo *viewInfo,char *frame_id, char *tag)
{
    //read frame id
    char id[5];
    if(fread(id,1,4,viewInfo->fptr) != 4)
    {
        printf("Error : Unable to read the frame\n");
        fclose(viewInfo->fptr);
        return failure;
    }
    id[4] = '\0';

    //read frame size
    int frame_size;
    if(fread(&frame_size,4,1,viewInfo->fptr) != 1)
    {
        printf("Error : Unable to read the frame size\n");
        fclose(viewInfo->fptr);
        return failure;
    }

    //convert the frame size from Big Endian to Little Endian
    convert_big_to_lit(&frame_size);

    //read the frame flags
    u8 flag[2];
    if(fread(flag,1,2,viewInfo->fptr) != 2)
    {
        printf("Error : Unable to read the flag\n");
        fclose(viewInfo->fptr);
        return failure;
    }

    //verify that the current frame matches the expected frame ID
    if(strcmp(id,frame_id) != 0)
    {
        printf("Error : Expected %s but found %s\n",frame_id,id);
        return failure;
    }

    //read the frame data
    char data[frame_size+1];
    if(fread(data, 1, frame_size, viewInfo->fptr) != frame_size)
    {
        printf("Error : Unable to read the data\n");
        fclose(viewInfo->fptr);
        return failure;
    }
    data[frame_size] = '\0';

    //display the tag value
    printf("%-10s : %s\n", tag, data + 1);

    return success;
}

Status view_tags(ViewInfo *viewInfo)
{
    printf("MP3 Tag Reader and Editor for ID3v2\n");

    //skip the 10 bytes header
    fseek(viewInfo->fptr, 10, SEEK_SET);

    printf("-------------------------------------\n");

    // Read and display each supported tag
    if(read_frame(viewInfo, "TIT2", "Title") == failure) return failure;
    if(read_frame(viewInfo, "TPE1", "Artist") == failure) return failure;
    if(read_frame(viewInfo, "TALB", "Album") == failure) return failure;
    if(read_frame(viewInfo, "TYER", "Year") == failure) return failure;
    if(read_frame(viewInfo, "TCON", "Genre") == failure) return failure;
    if(read_frame(viewInfo, "COMM", "Comment") == failure) return failure;

    printf("-------------------------------------\n");

    return success;
}



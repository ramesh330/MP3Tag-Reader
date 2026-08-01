#include"id3_writer.h"
#include<string.h>
#include<stdlib.h>

Status read_and_validate_edit(EditInfo *editInfo,char *argv[])
{
    //store the tag symbol(-t,-a,..)to editInfo->edit_option
    editInfo->edit_option = argv[2];
    
    //store the new tag to editInfo->new_data
    editInfo->new_data = argv[3];

    //check whether the source file has a .mp3 extension and store to structure variable
    char *ptr = strstr(argv[4],".mp3");
    if(ptr == NULL || strcmp(ptr,".mp3") != 0)
    {
        printf("Error : Invalid source file name\n");
        return failure;
    }
    editInfo->src_file = argv[4];

    //store the temporary destination file name
    editInfo->dest_file = "Default.mp3";

    return success;
}

Status copy_header(EditInfo *editInfo)
{

    //Open file pointers
    editInfo->fptr_src = fopen(editInfo->src_file,"rb");
    if(editInfo->fptr_src == NULL)
    {
        printf("Error : Unable to open the source file\n");
        return failure;
    }

    editInfo->fptr_dest = fopen(editInfo->dest_file,"wb");
    if(editInfo->fptr_dest == NULL)
    {
        printf("Error : Unable to open the default file\n");
        return failure;
    }

    // Copy the 10 bytes header
    char header[10];
    if(fread(header,1,10,editInfo->fptr_src) != 10)
    {
        printf("Error : Unable to read the data\n");
        fclose(editInfo->fptr_src);
        return failure;
    }
    if(fwrite(header,1,10,editInfo->fptr_dest) != 10)
    {
        printf("Error : Unable to write the data\n");
        fclose(editInfo->fptr_src);
        fclose(editInfo->fptr_dest);
        return failure;
    }

    return success;
}

void convert_big_to_little(int *size)
{
    u8 *bytes = (u8 *)size;
    for (int i = 0; i < 2; i++)
    {
        u8 temp = bytes[i];
        bytes[i] = bytes[3 - i];
        bytes[3 - i] = temp;
    }
}

Status edit_frame(EditInfo *editInfo)
{
    int frame_size;
    char flags[2];
    
    //checking which id frame needs to be edited
    char *required_frame = NULL;

    if (strcmp(editInfo->edit_option, "-t") == 0)
        required_frame = "TIT2";
    else if (strcmp(editInfo->edit_option, "-a") == 0)
        required_frame = "TPE1";
    else if (strcmp(editInfo->edit_option, "-A") == 0)
        required_frame = "TALB";
    else if (strcmp(editInfo->edit_option, "-y") == 0)
        required_frame = "TYER";
    else if (strcmp(editInfo->edit_option, "-g") == 0)
        required_frame = "TCON";
    else if (strcmp(editInfo->edit_option, "-c") == 0)
        required_frame = "COMM";
    else
    {
        printf("Error : Invalid Tag symbol. < -t/-a/-A/-y/-g/-c >\n");
        return failure;
    }

    char frame_id[5];
    frame_id[4] = '\0';

    //read each frame id from the source file 
    while (fread(frame_id, 1, 4, editInfo->fptr_src) == 4)
    {
        if (strcmp(frame_id, "TIT2") != 0 &&
        strcmp(frame_id, "TPE1") != 0 &&
        strcmp(frame_id, "TALB") != 0 &&
        strcmp(frame_id, "TYER") != 0 &&
        strcmp(frame_id, "TCON") != 0 &&
        strcmp(frame_id, "COMM") != 0)
        {
        fseek(editInfo->fptr_src, -4, SEEK_CUR);
        break;
        }
        /* Read frame size */
        if (fread(&frame_size, 4, 1, editInfo->fptr_src) != 1)
            break;

        // convert big endian to little endian
        convert_big_to_little(&frame_size);

        //read the flag
        if (fread(flags, 1, 2, editInfo->fptr_src) != 2)
            break;

            //verify whether frame id and requires id is same or not
        if (strcmp(frame_id, required_frame) == 0)
        {
            //write frame id to destination file
            fwrite(frame_id,1,4,editInfo->fptr_dest);

            //write the new size to destination file
            int new_size = strlen(editInfo->new_data)+1;
            convert_big_to_little(&new_size);
            fwrite(&new_size,4,1,editInfo->fptr_dest);

            //write the flags
            fwrite(flags,1,2,editInfo->fptr_dest);

            char encoding = 0x00;
            fwrite(&encoding, 1, 1, editInfo->fptr_dest);

            fwrite(editInfo->new_data,1,strlen(editInfo->new_data), editInfo->fptr_dest);

            fseek(editInfo->fptr_src, frame_size, SEEK_CUR);
        }
        else
        {
            //if frame id and requires id is not same
            fwrite(frame_id,1,4,editInfo->fptr_dest);

            int data_size = frame_size;
            convert_big_to_little(&frame_size);
            fwrite(&frame_size,4,1,editInfo->fptr_dest);

            fwrite(flags,1,2,editInfo->fptr_dest);

            char *buffer = malloc(data_size);
            if(buffer == NULL)
            return failure;

            if(fread(buffer,1,data_size,editInfo->fptr_src) != data_size)
            {
                free(buffer);
                return failure;
            }
           
            fwrite(buffer,1,data_size,editInfo->fptr_dest);
            free(buffer);
        }
    }
    return success;

}

Status copy_remaining_data(EditInfo *editInfo)
{
    // Copy all remaining data from source to destination
    char buffer[1024];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), editInfo->fptr_src)) > 0)
    {
        if (fwrite(buffer, 1, bytes_read, editInfo->fptr_dest) != bytes_read)
        {
            fclose(editInfo->fptr_src);
            fclose(editInfo->fptr_dest);
            return failure;
        }
    }

    //close the both files after copying 
    fclose(editInfo->fptr_src);
    fclose(editInfo->fptr_dest);

    //delete the original source file
    if (remove(editInfo->src_file) != 0)
    {
        printf("Error : Unable to remove source file\n");
        return failure;
    }

    // Rename the temporary file to the original file name
    if (rename(editInfo->dest_file, editInfo->src_file) != 0)
    {
        printf("Error : Unable to rename destination file\n");
        return failure;
    }

    return success;
}
#include <stdio.h>
#include "encode.h"
#include "types.h"
#include<string.h>
#include<stdlib.h>
/* Function Definitions */
int cmp;
Size Capacity;
char *ch;
/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if(strstr(argv[2],".bmp")!=NULL)
    {
        encInfo->src_image_fname = argv[2];
    }
    else{
    return e_failure;
    }

    if((strstr(argv[3],"."))!=NULL)
    {
        encInfo->secret_fname = argv[3];
    }
    else
     return  e_failure;

    if(argv[4]!=NULL)
    {
         if((strstr(argv[4],".bmp"))!=NULL)
         {
        encInfo->stego_image_fname = argv[4];
         }
    }
    else
    {
        encInfo->stego_image_fname = "stego.bmp";
    }
    return e_success;
}

OperationType check_operation_type(char *argv[])
{
    if((strcmp(*argv,"-e"))==0)
    {
        return e_encode;
    }
    else if((strcmp(*argv,"-d"))==0)
    {
        return e_decode;
    }
    else
    {
        return  e_unsupported;
    }
}
Status check_capacity(EncodeInfo *encInfo)
{
    
    Capacity.size_magic=2;
    Capacity.var_exten=4;
    Capacity.var_data=4;
    uint tottal=0;
    tottal+=Capacity.size_magic;
    tottal+=Capacity.var_exten;
    tottal+=Capacity.var_data;
    ch=strchr(encInfo->secret_fname,'.');
    Capacity.exten_size=strlen(ch);
    tottal+=Capacity.exten_size;
    Status s2=open_files(encInfo);
    if(s2==e_failure)
    {
       printf("Can't open file's\n");
       return e_failure;
    }
    Capacity.data_size = get_file_size(encInfo->fptr_secret);
    tottal+=Capacity.data_size;
    cmp=get_image_size_for_bmp(encInfo->fptr_src_image);
    if(cmp<(8*tottal))
    {
        return e_failure;
    }
    else
    {
    return e_success;
    }
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr,0,SEEK_END);
    long int num=ftell(fptr);
    rewind(fptr);
    return num;
}
Status do_encoding(EncodeInfo *encInfo)
{
        if(e_failure == copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image))
        {
            printf("Error while copying the header\n");
            return e_failure;
        }
     
        if(e_failure ==encode_magic_string("#*",encInfo))
        {
            printf("Error while encoding the magic string\n");
            return e_failure;
        }

        if(e_failure==encode_secret_file_extn_size(ch,encInfo))
        {
            printf("Error while encoding the file extension size\n");
            return e_failure;
        }
        
        if(e_failure==encode_secret_file_size(encInfo))
        {
            printf("Error while encoding the secret file size\n");
            return e_failure;
        }

        if(e_failure==encode_secret_file_data(encInfo))
        {
            printf("Error while encoding the secret file data\n");
            return e_failure;
        }


        if(e_failure==copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image))
        {
            printf("Error while encoding the remaining data\n");
            return e_failure;
        }


        
        if(e_failure==close_files(encInfo))
        {
            printf("Error while closing the files\n");
            return e_failure;
        }

}
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    unsigned char ptr[54];
    rewind(fptr_src_image);
     fread(ptr,54,1,fptr_src_image);
    rewind(fptr_dest_image);
     fwrite(ptr,54,1,fptr_dest_image);
     return e_success;
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{  
    char pu;
    int mask;
    for(int i=0;i<2;i++)
    {
    for(int j=7;j>=0;j--)
    {
        fread(&pu,1,1,encInfo->fptr_src_image);
        pu=(pu&0Xfe);
        if(magic_string[i]&(1<<j))
        {
           mask=1;
        }
        else
        {
            mask=0;
        }
        pu=pu|mask;
        fwrite(&pu,1,1,encInfo->fptr_stego_image);
    }
    }
     return e_success; 
}
Status encode_secret_file_extn_size(const char *file_extn, EncodeInfo *encInfo)
{
    char pu;
    int size;
    int mask;
    size=strlen(file_extn);
    for(int i=31;i>=0;i--)
    {
        fread(&pu,1,1,encInfo->fptr_src_image);
        pu=(pu&0Xfe);
        if(size&(1<<i))
        {
        mask=1;
        }
        else
        {
        mask=0;
        }
        pu=pu|mask;
        fwrite(&pu,1,1,encInfo->fptr_stego_image);
    }
 
    for(int i=0;i<size;i++)
    {
        for(int j=7;j>=0;j--)
        {
            fread(&pu,1,1,encInfo->fptr_src_image);
            pu=(pu&0xfe);
            if(file_extn[i]&(1<<j))
            {
            mask=1;
            }
            else
            {
                mask=0;
            }
            pu=pu|mask;
            fwrite(&pu,1,1,encInfo->fptr_stego_image);
        }
    }

    return e_success;
}


Status encode_secret_file_size(EncodeInfo *encInfo)
{   
    char pu;
    char mask;
    fseek(encInfo->fptr_secret,0,SEEK_END);
    long int size=ftell(encInfo->fptr_secret);
    

    for(int i=31;i>=0;i--)
    {
        fread(&pu,1,1,encInfo->fptr_src_image);
        pu=(pu&0Xfe);
        if(size&(1<<i))
        {
        mask=1;
        }
        else
        {
        mask=0;
        }
        pu=pu|mask;
        fwrite(&pu,1,1,encInfo->fptr_stego_image);
    }

    return e_success;
}
Status encode_secret_file_data(EncodeInfo *encInfo)
{
   char pu;
   int mask;
    fseek(encInfo->fptr_secret,0,SEEK_END);
    long int size=ftell(encInfo->fptr_secret);
   char p1[size];
   rewind(encInfo->fptr_secret);
    fread(p1,size,1,encInfo->fptr_secret);
    p1[size]='\0';
   
    for(int i=0;i<size;i++)
    {
        for(int j=7;j>=0;j--)
        {
            fread(&pu,1,1,encInfo->fptr_src_image);
            pu=(pu&0Xfe);
            if(p1[i]&(1<<j))
            {
                
            mask=1;
            }
            else
            {
               
                mask=0;
            }
            pu=pu|mask;
            fwrite(&pu,1,1,encInfo->fptr_stego_image);
        }
    }

    return e_success;
}
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char pu;
    while(!feof(fptr_src))
    {
        fread(&pu,1,1,fptr_src);
        fwrite(&pu,1,1,fptr_dest);
    }
  return e_success;
}
Status close_files(EncodeInfo *encInfo)
{
    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_stego_image);
    fclose(encInfo->fptr_secret);
    return e_success;
}
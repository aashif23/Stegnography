#include<stdio.h>
#include"decode.h"
#include<string.h>
int size ;
int size_data;
int str_len;
Status open_files_secret(EncodeInfo *encInfo)
{
     // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "w");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }
}
Status open_files_decode(EncodeInfo *encInfo)
{

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "r");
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
Status do_decoding(EncodeInfo *encInfo)
{
    if(e_failure == decode_secret_file_extn_size(encInfo))
    {
        printf("Error while decoding\n");
    }
    
    if(e_failure == decode_secret_file_extn(encInfo))
    {
        printf("Error while decoding\n");
    }

    if(e_failure==decode_secret_file_size(encInfo))
    {
        printf("Error while decoding\n");
    }

    if(e_failure==decode_secret_file_data(encInfo))
    {
        printf("Error while decoding\n");
    }
}
Status decode_secret_file_data(EncodeInfo *encInfo)
{
     char decode[size_data];
    char store=0;
    char p;
    char mask;
   
    for(int i=0;i<size_data;i++)
    {
        store=0;
        for(int j=7;j>=0;j--)
        {
            fread(&p,1,1,encInfo->fptr_stego_image);
               p=p&1;
               mask=p<<j;
               store=store|mask;            
        }
        decode[i]=store;
    }
    decode[size_data]='\0';\
   fwrite(decode,size_data,1,encInfo->fptr_secret);
   return e_success;
}
Status decode_secret_file_size(EncodeInfo *encInfo)
{
    char p;
    int mask;
    
     for(int j=31;j>=0;j--)
        {
            fread(&p,1,1,encInfo->fptr_stego_image);
             p=p&1;
            mask=p<<j;
            size_data=size_data|mask;  
        }
        
        

    return e_success;
}
Status decode_secret_file_extn(EncodeInfo *encInfo)
{
    char decode[str_len+size];
    char store=0;
    char p;
    char mask;
    for(int i=0;i<size;i++)
    {
        store=0;
        for(int j=7;j>=0;j--)
        {
            fread(&p,1,1,encInfo->fptr_stego_image);
               p=p&1;
               mask=p<<j;
               store=store|mask;            
        }
        decode[i]=store;
    }
    decode[size]='\0';
    encInfo->secret_fname=strcat(encInfo->secret_fname,decode);
    printf("%s",encInfo->secret_fname);
   open_files_secret(encInfo);
   return e_success;  
}
Status decode_secret_file_extn_size(EncodeInfo *encInfo)
{
    char p;
    int mask;
     for(int j=31;j>=0;j--)
        {
            fread(&p,1,1,encInfo->fptr_stego_image);
             p=p&1;
            mask=p<<j;
            size=size|mask;  
        }
    return e_success;
}
Status decode_magic_string( EncodeInfo *encInfo)
{
    open_files_decode(encInfo);
    fseek(encInfo->fptr_stego_image,54,SEEK_SET);
    
    char str[3]="#*";
    //printf("enter the magic string\n");
    //scanf(" %s",str);
    char p;
    int store=0;
    char decode[3];
    int mask=0;
    for(int i=0;i<2;i++)
    {
        store=0;
        for(int j=7;j>=0;j--)
        {
            fread(&p,1,1,encInfo->fptr_stego_image);
               p=p&1;
               mask=p<<j;
               store=store|mask;            
        }
        decode[i]=store;
    }
    decode[3]='\0';
   if(!(strcmp(decode,str)))
   return e_success;
   else
   return e_failure;
    
}
Status read_and_validate_decode_args(char *argv[], EncodeInfo *encInfo)
{
    if(argv[2]!=NULL)
    {
         if((strstr(argv[2],".bmp"))!=NULL)
         {
        encInfo->stego_image_fname = argv[2];
         }
    }
    else
    {
        encInfo->stego_image_fname = "stego.bmp";
    }
    if((argv[3])!=NULL)
    {
        encInfo->secret_fname = argv[3];
        str_len=strlen(encInfo->secret_fname);
    }
    else
     return  e_failure;

    return e_success;
}
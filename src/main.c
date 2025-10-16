#include <stdio.h>
#include <stdlib.h>
#include <mach-o/dyld.h>
#include <stdarg.h>
#include <string.h>
#include "zip.h"


#define HAS_ARG(argc,argv,...) has_arg(argc,argv,__VA_ARGS__, NULL)

typedef struct{
    const char *next;
    int ok;
}HasArgResult;

static inline HasArgResult __has_arg(int argc, char **argv, ...) {
    HasArgResult result = {0};
    va_list args;
    va_start(args, argv);

    const char *alias = NULL;
    while ((alias = va_arg(args, const char*))) {
        for (int i = 1; i < argc; i++) {
            const char * arg_val =argv[i];
            if (strcmp(arg_val, alias) == 0) {
                if(i<(argc-1)){
                    result.next=argv[i+1];
                }
                result.ok=1;
                va_end(args);
                return result;
            }
        }
    }
    va_end(args);
    return result;
}

#define has_arg(argc,argv,...) __has_arg(argc,argv,__VA_ARGS__,NULL)

int list(const char* name) {
    printf("listing file in %s\n",name);
    struct zip_t *zip = zip_open(name, 0, 'r');
    if(zip == NULL){
        printf("cannot open %s\n",name);
        return 1;
    }
    int i, n = zip_entries_total(zip);
    for (i = 0; i < n; ++i) {
        zip_entry_openbyindex(zip, i);
        {
            const char *name = zip_entry_name(zip);
            int isdir = zip_entry_isdir(zip);
            unsigned long long size = zip_entry_size(zip);
            unsigned int crc32 = zip_entry_crc32(zip);
            printf("%s : is dir %d size %llu crc %u \n",name,isdir,size,crc32);
        }
        zip_entry_close(zip);
    }
    zip_close(zip);
    return 0;
}

int extract(const char* name,const char* filename) {
    printf("extracting %s from %s\n",filename,name);
    unsigned char *buf;
    size_t bufsize;

    struct zip_t *zip = zip_open(name, 0, 'r');
    if(zip == NULL){
        printf("cannot open %s\n",name);
        return 1;
    }
    if(zip_entry_open(zip, filename)<0){
        printf("entry %s not found in %s\n",filename,name);
        zip_close(zip);
        if(list(name)!=0){
            printf("cannot list %s\n",name);
        };
        return 2;
    }
    bufsize = zip_entry_size(zip);
    if (bufsize==0){
        printf("entry %s is zero sized in %s\n",filename,name);
        zip_entry_close(zip);
        zip_close(zip);
        return 3;
    }

    buf = calloc(sizeof(unsigned char), bufsize);
    if(buf==NULL){
        printf("cannot alloced %lu bytes for %s\n",bufsize,filename);
        zip_entry_close(zip);
        zip_close(zip);
        return 4;
    }
    if(zip_entry_noallocread(zip, (void *)buf, bufsize)==0){
        printf("read 0 byte for %s\n",filename);
        zip_entry_close(zip);
        zip_close(zip);
        free(buf);
        return 4;
    }
    printf("content of %s\n%.*s\n",filename,(int)bufsize,buf);
    zip_entry_close(zip);
    zip_close(zip);
    free(buf);
    return 0;
}

int run(int argc, char **argv) {
    char path[1024];
    uint32_t size = sizeof(path);

    if (_NSGetExecutablePath(path, &size) != 0) {
        fprintf(stderr, "cannot find exe path\n");
        return 1;
    }

    HasArgResult result ={0};
    result = has_arg(argc,argv,"-from");
    if(result.ok && result.next != NULL && result.next[0]!= '-'){
        return extract(path,result.next);
    }

    result =has_arg(argc,argv,"-list");
    if(result.ok){
        return list(path);
    }

    result = has_arg(argc,argv,"-extract");
    if(result.ok){
        if(result.next != NULL && result.next[0]== '-'){
            printf("you must define a file to extract\ncmd -extract fname\n");
            return 1;
        }
        return extract(path,result.next);
    }

    printf("you need to provide a command to excute\n");
    return 2;
}


int main(int argc, char**argv){
    return run(argc,argv);
}

// int main(){
//     char* argv[3]={
//         "le-program",
//         "-extract",
//         "build.c",
//     };
//     return run(sizeof(argv)/sizeof(argv[0]),argv);
// }

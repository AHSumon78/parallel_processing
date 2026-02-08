#include<mpi.h>
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define fileName "words.txt"
#define PATTERN "orthopter"
#define MAX_MATCHES 100

char *file_read(const char *filename, long *length){
    FILE *fp = fopen(filename,"r");
    if(fp == NULL){
        printf("file opening error\n");
        exit(1);
    }
    fseek(fp,0,SEEK_END);
    *length = ftell(fp);
    fseek(fp,0,SEEK_SET);

    char *text = (char*)malloc((*length +1)*sizeof(char));
    fread(text,1,*length,fp);
    text[*length]='\0';
    fclose(fp);
    return text;
}

int main(int argc,char *argv[]){
 
    int pattern_length = strlen(PATTERN);
 
    int rank, size;
    MPI_Init(&argc,&argv);
    MPI_Comm_rank(MPI_COMM_WORLD,&rank);
    MPI_Comm_size(MPI_COMM_WORLD,&size);
    char *TEXT = NULL;
    long text_length =0;
    if(rank == 0){
        TEXT = file_read(fileName,&text_length);
       
        if(!TEXT){
            printf("Error file reading\n");
            MPI_Abort(MPI_COMM_WORLD,1);
        }
    }
    MPI_Bcast(&text_length,1,MPI_LONG,0,MPI_COMM_WORLD);

    if(rank!=0){
        TEXT = (char *)malloc((text_length+1)*sizeof(char));
        if(!TEXT){
            printf("Memory allocation error\n");
            MPI_Abort(MPI_COMM_WORLD,1);
        }
    }
    MPI_Bcast(TEXT,text_length+1,MPI_CHAR,0,MPI_COMM_WORLD);


    int chunk = text_length/size;
    int start = rank * chunk;
    int end = (rank == (size-1))? text_length : (start + chunk);
    
    int local_indexes[MAX_MATCHES];
    int local_count = 0;
    
    
    for(int i=start;i<end-pattern_length;i++){

        if(strncmp(&TEXT[i],PATTERN,pattern_length)==0){
            local_indexes[local_count++]= i;
        }

    }

    int *global_count = NULL;

    if(rank == 0){
        global_count = (int *)malloc(size*sizeof(int));
    }

    MPI_Gather(&local_count,1,MPI_INT,global_count,1,MPI_INT,0,MPI_COMM_WORLD);

    int *displs =NULL;
    int *all_indexes =NULL;
    int total = 0;

    if(rank == 0){
        displs = (int *)malloc(size*sizeof(int));
        displs[0]=0;
        for(int i=0;i<size;i++){
            total+=global_count[i];
            if(i>0){
                displs[i]=displs[i-1]+global_count[i-1];
            }
        }
        all_indexes = (int *)malloc(size*sizeof(int));
    }

    MPI_Gatherv(local_indexes,local_count,MPI_INT,all_indexes,global_count,displs,MPI_INT,0,MPI_COMM_WORLD);
    if(rank==0){
        printf("text length %d\n",text_length);
        if(total == 0){
            printf("\"%s\" Not found in the Text.\n",PATTERN);

    }
    else {
        printf("\"%s\" found at positions: [",PATTERN);
        for(int i=0;i<total;i++){
            printf("%d ",all_indexes[i]);
        }
        printf("]\n");
    }
}

    

    MPI_Finalize();
    return 0;


}
int count_spaces(const char *str){
    int count = 0;
    for(int i=0;str[i]!='\0';i++){
        if(str[i]==' '){
            count++;
        }
    }
    return count;
}
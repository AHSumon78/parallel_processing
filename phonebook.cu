%%writefile cuda.cu
#include<bits/stdc++.h>
#include<cuda.h>

#define MAX_LINES 1024
#define MAX_LEN 256

__device__ bool match(const char *line,const char *ptn){
    int j=0;
    for(int i=0;line[i]!='\0';i++){
         j=0;
         while((line[i+j]!='\0' && ptn[j]!='\0') && line[i+j]==ptn[j])j++;
         if(ptn[j]=='\0'){
            return true;
         }
    }
    return false;
}
__global__ void searchKernel(char *phonebook,char *pattern,int *result,int total){
    int id = threadIdx.x + (blockIdx.x*blockDim.x);
    if(id<total){
        char *line = phonebook + id*MAX_LEN;
        result[id] =  match(line,pattern)?1:0;
    }
}

int main(int argc,char *argv[]){
    if(argc<3){
        printf("<file_name> <search_item>\n");
        return 1;
    }

    char *pattern;
    pattern = argv[2];

    FILE *fp = fopen(argv[1],"r");
    char phonebook[MAX_LINES][MAX_LEN];
    int count=0;
    while(count<MAX_LINES && fgets(phonebook[count],MAX_LEN,fp)){
        count++;
    }
    int result[MAX_LINES];

    //device memory
    char *dPhonebook;
    char *dPattern;
    int *dResult;
    cudaMalloc(&dPhonebook,count*MAX_LEN*sizeof(char));
    cudaMalloc(&dPattern,(strlen(pattern)+1)*sizeof(char));
    cudaMalloc(&dResult,count*sizeof(int));

    cudaMemcpy(dPattern,pattern,(strlen(pattern)+1)*sizeof(char),cudaMemcpyHostToDevice);
    cudaMemcpy(dPhonebook,phonebook,count*MAX_LEN*sizeof(char),cudaMemcpyHostToDevice);

    cudaEvent_t start,stop;
    cudaEventCreate(&start);
    cudaEventCreate(&stop);
    cudaEventRecord(start);


    int threads =256;
    int blocks = (count + threads-1)/threads;

    searchKernel<<<blocks,threads>>>(dPhonebook,dPattern,dResult,count);

    cudaDeviceSynchronize();
    cudaEventRecord(stop);
    cudaEventSynchronize(stop);
    float time;
    cudaEventElapsedTime(&time,start,stop);
    cudaMemcpy(result,dResult,count*sizeof(int),cudaMemcpyDeviceToHost);

    FILE *wp = fopen("output1.txt","w");
    printf("Program complete execution in %f ms\n",time);

    for(int i=0;i<count;i++){
        if(result[i]){
            fprintf(wp,"%s",phonebook[i]);
        }
    }
    cudaFree(&dPhonebook);
    cudaFree(&dPattern);
    cudaFree(&dResult);
    return 0;

}
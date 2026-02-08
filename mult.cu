%%writefile mult.cu
#<include<bits/stdc++>
#include<cuda.h>

__global__ void mult(float *A,float *B,float *C,int k,int m,int n,int p){
    int id = threadIdx.x +(blockIdx*blockDim.x);

    int total = k*m*p;

    if(id<total){
        int mat = id/(m*p);
        int rem = id%(m*p);
        int row = rem/p;
        int col = rem % p;
        float sum=0.0;
        for(int j=0;j<n;j++){
            sum += A[mat*m*n + row*n + j]*B[mat*n*p + j*p + col];
        }
        C[id]=sum;
    }
}

int main(int agrc,char *argv[]){

    if(arc<6){
        printf("<threads> <matrix> <row> <col-a,row-b> <col>");
        return 1;
    }
    int threads = atoi(argv[1]);
    int k = atoi(argv[2]);
    int m = atoi(argv[3]);
    int n = atoi(argv[4]);
    int p = atoi(argv[5]);
    int sizeA = (k*m*n)*sizeof(float);
    int sizeB = (k*n*p)*sizeof(float);
    int sizeC = (k*m*p)*sizeof(float);

    float *hA=(float*)malloc(sizeA);
    float *hB=(float*)malloc(sizeB);
    float *hC=(float*)malloc(sizeC);

    
}
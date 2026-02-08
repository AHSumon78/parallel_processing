#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<mpi.h>

int main(int argc,char *argv[]){
    MPI_Init(&argc,&argv);
    int rank,size;
    MPI_Comm_rank(MPI_COMM_WORLD,&rank);
    MPI_Comm_size(MPI_COMM_WORLD,&size);
    int k=4;
    int m=4;
    int n=5;
    int p=4;
    if (k % size != 0 && rank == 0) {
    printf("K must be divisible by number of processes\n");
    MPI_Abort(MPI_COMM_WORLD, 1);
}


if(rank ==0){
    srand(time(NULL));
}
    int chunk = k/size;
    float *A,*B,*C;
    float *localA,*localB,*localC;
    localA = (float*)malloc(chunk*m*n*sizeof(float));
    localB = (float*)malloc(chunk*n*p*sizeof(float));
    localC = (float*)malloc(chunk*m*p*sizeof(float));
    if(rank == 0){
        A = (float*)malloc(k*m*n*sizeof(float));
        B = (float*)malloc(k*n*p*sizeof(float));
        C = (float*)malloc(k*m*p*sizeof(float));
    

    for(int i=0;i<(k*m*n);i++){
        A[i] = rand()%5;
    }
    for(int i=0;i<(k*n*p);i++){
        B[i] = rand()%5;
    }
    
    for(int i=1;i<size;i++){
        MPI_Send(A+i*chunk*m*n,chunk*m*n,MPI_FLOAT,i,0,MPI_COMM_WORLD);
        MPI_Send(B+i*chunk*n*p,chunk*n*p,MPI_FLOAT,i,1,MPI_COMM_WORLD);
    }

    for(int i=0;i<(chunk*m*n);i++){
        localA[i] = A[i];
    }
     for(int i=0;i<(chunk*n*p);i++){
        localB[i] = B[i];
    }
}
else{
    MPI_Recv(localA,chunk*m*n,MPI_FLOAT,0,0,MPI_COMM_WORLD,MPI_STATUS_IGNORE);
    MPI_Recv(localB,chunk*n*p,MPI_FLOAT,0,1,MPI_COMM_WORLD,MPI_STATUS_IGNORE);
}
for(int mat=0;mat<chunk;mat++){
    for(int i=0;i<m;i++){
        for(int j=0;j<p;j++){
            float sum=0.0;
            for(int x=0;x<n;x++){
                sum += localA[mat*m*n + i*n + x]*localB[mat*n*p + x*p+j];
            }
            localC[mat*m*p + i*p +j] =sum;
        }
    }
}

if(rank ==0){
    for(int i=0;i<chunk*m*p;i++){
        C[i]= localC[i];
    }
    for(int i=1;i<size;i++){
        MPI_Recv(C+i*chunk*m*p,chunk*m*p,MPI_FLOAT,i,2,MPI_COMM_WORLD,MPI_STATUS_IGNORE);
    }

    printf("A[0]\n");
    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            printf("%f ",A[i*n +j]);
        }
         printf("\n");
    }
     printf("B[0]\n");
    for(int i=0;i<n;i++){
        for(int j=0;j<p;j++){
            printf("%f ",B[i*p+j]);
        }
         printf("\n");
    }
      printf("C[0]\n");
    for(int i=0;i<m;i++){
        for(int j=0;j<p;j++){
            printf("%f ",C[i*p+j]);
        }
         printf("\n");
    }
}
else{
    MPI_Send(localC,chunk*m*p,MPI_FLOAT,0,2,MPI_COMM_WORLD);
}
MPI_Finalize();
free(localA);
free(localB);
free(localC);
if(rank == 0){
    free(A); free(B); free(C);
}

return 0;

}
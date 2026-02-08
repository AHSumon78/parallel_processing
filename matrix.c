#include<mpi.h>
#include<stdio.h>

#define N 4

int main(int argc,char *argv[]){
    int rank,size;

    MPI_Init(&argc,&argv);
    MPI_Comm_rank(MPI_COMM_WORLD,&rank);
    MPI_Comm_size(MPI_COMM_WORLD,&size);

    int A[N][N] ={
        {1,2,3,4},
        {5,6,7,8},
        {1,1,1,1},
        {2,2,2,2}
    };
    int B[N][N] = {
        {1,0,0,1},
        {0,1,1,0},
        {1,0,1,0},
        {0,1,0,1}
    };
    int C[N][N] = {0};
    if(N%size!=0){
        MPI_Abort(MPI_COMM_WORLD,1);
        return -1;
    }

    int row_per_proc = N/size;
    int start = rank*row_per_proc;
    int end = start + row_per_proc;

    for(int i= start;i<end ; i++){
        for(int j=0;j<N;j++){
            for(int k=0;k<N;k++){
                C[i][j]+=A[i][k]*B[k][j];
            }
        }
    }

    MPI_Reduce(rank==0?MPI_IN_PLACE:C,C,N*N,MPI_INT,MPI_SUM,0,MPI_COMM_WORLD);
    if(rank == 0 ){
        printf("Result Matrix:\n");
        for(int i=0;i<N;i++){
            for(int j=0;j<N;j++){
                printf("%d ",C[i][j]);
            }
            printf("\n");
        }
    }
    MPI_Finalize();
    return 0;


}
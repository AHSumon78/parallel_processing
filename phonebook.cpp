#include<vector>
#include<iostream>
#include<sstream>
#include<fstream>
#include<mpi.h>
using namespace std;

void send(const string &text,int receiver){
    int len = text.size()+1;
    MPI_Send(&len,1,MPI_INT,receiver,1,MPI_COMM_WORLD);
    MPI_Send(text.c_str(),len,MPI_CHAR,receiver,1,MPI_COMM_WORLD);
}
string receive(int sender){
    int len;
    MPI_Recv(&len,1,MPI_INT,sender,1,MPI_COMM_WORLD,MPI_STATUS_IGNORE);
    char *buf =new char[len];
    MPI_Recv(buf,len,MPI_CHAR,sender,1,MPI_COMM_WORLD,MPI_STATUS_IGNORE);
    string res(buf);
    delete[] buf;
    return res;
}
string vector_to_string(vector<string> &lines,int start,int end){
    int total = lines.size();
    string result;
    for(int i=start;i<min(total,end);i++){
        result += lines[i]+"\n";
    }
    return result; 
}
vector<string> string_to_vector(const string &text){
    vector<string> result;
    istringstream iss(text);
    string line;
    while(getline(iss,line)){
        if(!line.empty())result.push_back(line);
    }
    return result;
}
string check(const string &line,const string &pattern){
    if(line.find(pattern)!=string::npos){
        return line +"\n";
    }
    else{
        return "";
    }
}
void read_phonebook(const string file,vector<string> &lines){

    ifstream f(file);
    if(!f.is_open()){
        cerr<<"can not open file:"<<file<<endl;
    }
    string line;
    while(getline(f,line)){
        if(!line.empty())lines.push_back(line);
    }

}

int main(int argc,char *argv[]){
    MPI_Init(&argc,&argv);
    int rank,size;
    MPI_Comm_rank(MPI_COMM_WORLD,&rank);
    MPI_Comm_size(MPI_COMM_WORLD,&size);
    if(rank==0){
      if(argc<3){
            cout<<"<filename> <search-item>\n";
            MPI_Finalize();
            return 1;
        }
    }
    string pattern = argv[2];

    if(rank ==0){
      
        
        vector<string> all_lines;
        read_phonebook(argv[1],all_lines);
        int total = all_lines.size();
        int chunk = (total +size-1)/size;

        for(int i=1;i<size;i++){
           string chunk_text = vector_to_string(all_lines,i*chunk,(i+1)*chunk);
           send(chunk_text,i);
        }
        string final_result;
        for(int i=0;i<min(total,chunk);i++){
            final_result += check(all_lines[i],pattern);
        }

        for(int i=1;i<size;i++){
            final_result+=receive(i);
        }
        ofstream out("output.txt");
        out<<final_result;
        cout<<"Execution complete\n";
    }
    else{
        string local_text=receive(0);
        vector<string> local_lines = string_to_vector(local_text);
        string local_result;
        for(string &p:local_lines){
            local_result += check(p,pattern);
        }
        send(local_result,0);
    }
    MPI_Finalize();
    return 0;
}
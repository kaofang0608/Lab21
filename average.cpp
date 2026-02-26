#include<iostream>
#include<fstream>
#include<string>
#include<cctype>
using namespace std;

int main(int argc , char *argv[]){
    if(argc<2){
        cout << "Please input numbers to find average." ;
    }
    else{
        double sum = 0;
        for (int i = 1; i < argc; i++) {
            sum += atof(argv[i]);
        }
        cout << "---------------------------------" << endl;
        cout << "Average of " << argc-1 << " numbers = " << sum / (argc-1) << endl;
        cout << "---------------------------------" << endl;
    }
    
    
}
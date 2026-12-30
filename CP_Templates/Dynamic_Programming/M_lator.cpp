#include<iostream>

#include<iomanip>
#include<cmath>

using namespace std;


ostream& setup(ostream &out){

    out << right << setw(10) << setprecision(5);
    return out;
}


int main(){


    cout << "n" << setup << "ln(n)" << setup << "log(n)" << endl;


    for(int i =2; i <= 100;i++){
        cout << i << setup  <<fixed << log((double)i) << 
        setup  <<fixed<< log10((double)i) << endl;
    }

    return 0;
}
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main(){
    ifstream fin("Book.txt");
    if (fin.fail()){
        cout <<"Error in file opening!" << endl;
        return 1;
    }
    int book_id;
    string booktitle;
    string author;
    string availability;
    int reservedmebid;
}

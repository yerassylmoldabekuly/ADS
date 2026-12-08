#include <iostream>
using namespace std;

class DynamicArray {

private:

    int* data;
    int currSize;
    int currCap;

public:

    DynamicArray() {

        data = nullptr;
        currSize = 0;
        currCap = 0;

    }

    ~DynamicArray() {
        delete[] data;
    }

    void push_back(int value ) {
        if(currSize == currCap){
            int newCap;

            if(currCap == 0){
                newCap = 1;
            }
            else{
                newCap = currCap * 2;
            }

            int* newData = new int[newCap];

            for(int i = 0; i < currSize; i++){
                newData[i] = data[i];
            }

            delete[] data;
            data = newData;

            currCap = newCap;
        }
        
        data[currSize] = value;
        currSize++;
    }

    void insert(int index, int value){

        if(index < 0 || index > currSize){
            cout << "Error: index out of bounds!" << endl;
            return;
        }

        if(currSize == currCap){
            int newCap = currCap + 1;

            int* newData = new int[newCap];

            for(int i = 0; i < currSize; i++){
                newData[i] = data[i];
            }

            delete[] data;
            data = newData;

            currCap = newCap;
            
        }

            int newindex = currSize;

            while(newindex > index){
                data[newindex] = data[newindex-1];

                newindex -= 1;        
            }
                
            data[index] = value;
            currSize += 1;        

    }

    void remove(int index){
        if(index < 0 || index >= currSize){
            cout << "Error: index out of bounds!" << endl;
            return;
        }

        int nSize = currSize - 1;
        int nindex = index;

        while(nSize > index){

            data[nindex] = data[nindex+1];
            nSize -= 1;
            nindex += 1;
        }

        currSize -= 1;     
    }

    int get(int index) {
        if(index < 0 || index >= currSize){
            cout << "Error: index out of bounds!" << endl;
            return 1;
        }
        else{
            return data[index];
        }
    }

    int size() {
        return currSize;
    }

    int capacity(){
        return currCap;
    }

};

int main(){

    DynamicArray myarr;

    int n;
    cout << "Сколько чисел хотите ввести? ";
    cin >> n;

    for(int i = 0; i < n; i++){
        int value;
        cin >> value;

        myarr.push_back(value);
    }

    cout << "Size: " << myarr.size() << endl;
    cout << "Capacity: " << myarr.capacity() << endl;

    for(int i = 0; i < myarr.size(); i++){
        cout << myarr.get(i) << " ";
    }

    cout << endl;

    int j, v;
    cout << "Enter an index and a value to insert: ";
    cin >> j >> v;
    myarr.insert(j, v);

    cout << "Size: " << myarr.size() << endl;
    cout << "Capacity: " << myarr.capacity() << endl;

    for(int i = 0; i < myarr.size(); i++){
        cout << myarr.get(i) << " ";
    }

    cout << endl;

    int i;
    cout << "Enter an index to remove the number: ";
    cin >> i;
    myarr.remove(i);

    cout << "Size: " << myarr.size() << endl;
    cout << "Capacity: " << myarr.capacity() << endl;

    for(int i = 0; i < myarr.size(); i++){
        cout << myarr.get(i) << " ";
    }

    cout << endl;

    return 0;




}
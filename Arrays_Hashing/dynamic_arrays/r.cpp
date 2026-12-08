#include <iostream>

using namespace std;

int main(){

    int first = 5;

    int* arr = new int[first];

    cout << "Enter " << first << " elements: ";

    for(int i = 0; i < first; i++){
        cin >> arr[i];
    }

    int second = 10;
    
    int* arr2 = new int[second];

    for (int i = 0; i < first; i++){
        arr2[i] = arr[i];
    }

    for (int i = first; i < second; i++){
        arr2[i] = 0;
    }

    cout << "Original array (size 5): ";

    for(int i = 0; i < first; i++){
        cout << arr[i] << " ";
    }

    cout << endl;

    delete[] arr;
    arr = nullptr;

    cout << "Array after resize (before filling new slots): ";
    for(int i = 0; i < second; i++){
        cout << arr2[i] << " ";
    }
    cout << endl;

    cout << "Enter " << first << " more values to fill the new space: ";

    for (int j = first; j < second; j++){
        cin >> arr2[j];
    }

    for(int i = 0; i < second; i++){
        cout << arr2[i] << " ";
    }
    cout << endl;

    delete[] arr2;
    arr2 = nullptr;

}
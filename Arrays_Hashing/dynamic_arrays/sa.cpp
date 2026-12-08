#include <iostream>

using namespace std;

int main(){

    int n;
    cin >> n;

    double* arr = new double[n];

    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }

    double sum = 0;

    for(int i = 0; i < n; i++){
        sum += arr[i];
    }

    delete[] arr;
    arr = nullptr;

    cout << "Sum: " << sum << endl;
    cout << "Average: " << sum/n;

}
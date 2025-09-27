#include <iostream>
using namespace std;
int recursiveArraySum(int* arr[], int sizes[], int dim) {
    int sum = 0;
    if (dim == 1) {
        int* lastArray = (int*)arr;
        for (int i = 0; i < sizes[0]; i++) {
            sum += lastArray[i];
        }
    }
    else {
        for (int i = 0; i < sizes[0]; i++) {
            sum += recursiveArraySum((int**)arr[i], sizes + 1, dim - 1);
        }
    }

    return sum;
}
int main() {
    int arr1[] = {1, 2, 3};
    int arr2[] = {4, 5};
    int arr3[] = {6, 7, 8, 9};

    int* arr[] = {arr1, arr2, arr3};
    int sizes[] = {3, 0};
    int totalSum = 0;
    for (int i = 0; i < 3; i++) {
        int rowSize = (i == 0) ? 3 : (i == 1) ? 2 : 4;
        totalSum += recursiveArraySum((int**)arr[i], &rowSize, 1);
    }

    cout << "Total sum = " << totalSum << endl;
    return 0;
}

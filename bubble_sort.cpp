#include<iostream>
#include<vector>
#include<omp.h>
using namespace std;

void bubble_sort(vector<int> &arr) {
    for (int i = 0; i < arr.size(); i++) {
        for (int j = 0; j < arr.size() - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void bubble_sort_odd_even(vector<int> &arr) { 
    bool isSorted = false; 
    while (!isSorted) { 
        isSorted = true; 
        #pragma omp parallel for reduction(&&:isSorted)
        for (int i = 0; i < arr.size() - 1; i += 2) { 
            if (arr[i] > arr[i + 1]) { 
                swap(arr[i], arr[i + 1]); 
                isSorted = false; 
            }
        } 
        #pragma omp parallel for reduction(&&:isSorted)
        for (int i = 1; i < arr.size() - 1; i += 2) { 
            if (arr[i] > arr[i + 1]) { 
                swap(arr[i], arr[i + 1]); 
                isSorted = false;
            }   
        }
    }   
}

int main() {
    vector<int> arr1(50000);
    for (int i = 0; i < arr1.size(); i++){
        arr1[i] = rand() % 50000;
    }

    vector<int> arr2 = arr1;

    double start1, end1, start2, end2;

    // Measure performance of parallel bubble sort using odd-even transposition
    start1 = omp_get_wtime();
    bubble_sort(arr1);
    end1 = omp_get_wtime();

    start2 = omp_get_wtime();
    bubble_sort_odd_even(arr2);
    end2 = omp_get_wtime();

    cout << "Sequential bubble sort time: " << end1 - start1 << endl;
    cout << "Parallel bubble sort using odd-even transposition time: " << end2 - start2 << endl;
    return 0;
}

#include<iostream>
#include<vector>
#include<algorithm>
#include<omp.h>
using namespace std;

void merge(vector<int> &arr, int l, int m, int r) {
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;
    vector<int> L(n1), R(n2);
    for (i = 0; i < n1; i++) {
        L[i] = arr[l + i];
    }
    for (j = 0; j < n2; j++) {
        R[j] = arr[m + j + 1];
    }
    i = 0;
    j = 0;
    k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        }
        else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) {
        arr[k++] = L[i++];
    }

    while (j < n2) {
        arr[k++] = R[j++];
    }    
}   

void merge_sort(vector<int> &arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;

        if (r - l < 1000) {
            merge_sort(arr, l, m);
            merge_sort(arr, m + 1, r);
        } else {
            #pragma omp task shared(arr)
            merge_sort(arr, l, m);
            #pragma omp task shared(arr)
            merge_sort(arr, m + 1, r);
            #pragma omp taskwait
        }
        merge(arr, l, m, r);
    }
}

void parallel_merge_sort(vector<int> &arr) {
    #pragma omp parallel
    {
        #pragma omp single
        merge_sort(arr, 0, arr.size() - 1);
    }
}

int main() {
    vector<int> myarr(10000000);
    for (int i = 0; i < myarr.size(); i++) {
        myarr[i] = rand() % 10000000;
    }
    vector<int> myarray = myarr;

    double start1, end1, start2, end2;

    start1 = omp_get_wtime();
    merge_sort(myarr, 0, myarr.size() - 1);
    end1 = omp_get_wtime();

    start2 = omp_get_wtime();
    parallel_merge_sort(myarray);
    end2 = omp_get_wtime();

    cout << "Sequential merge sort time: " << end1 - start1 << endl;
    cout << "Parallel merge sort time: " << end2 - start2 << endl;
    return 0;
}

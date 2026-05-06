#include<iostream>
#include<vector>
#include<algorithm>
#include<omp.h>
using namespace std;

void min_reduction(vector<int> &arr) {
    int min_val = 999;
    #pragma omp parallel for reduction(min: min_val)
    for (int i = 0; i < arr.size(); i++){
        if (arr[i] < min_val) {
            min_val = arr[i];
        }
    }
    cout << "Minimum value: " << min_val << endl;
}

void max_reduction(vector<int> &arr) {
    int max_val = -1;
    #pragma omp parallel for reduction(max: max_val)
    for (int i = 0; i < arr.size(); i++){
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }
    cout << "Maximum value: " << max_val << endl;
}
void sum_reduction(vector<int> &arr) {
    int sum = 0;
    #pragma omp parallel for reduction(+: sum)
    for (int i = 0; i < arr.size(); i++) {
        sum += arr[i];
    }
    cout << "Sum of all elements: " << sum << endl;
}

void avg_reduction(vector<int> &arr) {
    int sum = 0;
    #pragma omp parallel for reduction(+: sum)
    for (int i = 0; i < arr.size(); i++) {
        sum += arr[i];
    }
    cout << "Average of elements: " << double(sum)/arr.size() << endl;
}

int main() {
    vector<int> myarr = {5, 7, 2, 1, 6, 3, 8, 4, 9};
    min_reduction(myarr);
    max_reduction(myarr);
    sum_reduction(myarr);
    avg_reduction(myarr);
    return 0;
}

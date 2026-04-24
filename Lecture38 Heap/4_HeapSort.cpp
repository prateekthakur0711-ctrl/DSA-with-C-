#include<iostream>
#include<vector>
using namespace std;

void heapify(vector<int> &heap, int n, int i){
    int largest = i;
    int left = 2*i + 1;
    int right = 2*i + 2;

    if (left < n && heap[left] > heap[largest]) largest = left;
    if (right < n && heap[right] > heap[largest]) largest = right;

    if (i != largest){
        swap(heap[i], heap[largest]);
        heapify(heap, n, largest);
    }
}

void heapSort(vector<int> &heap, int n){
    for (int i = n/2 - 1; i >= 0; i--) heapify(heap, n, i); // first heapify 

    for (int i = n - 1; i > 0; i--){
        swap(heap[i], heap[0]); // store max at last
        heapify(heap, i, 0);    // then heapify the remaining elements
    }
}

int main(){
    vector<int> heap = {7, 93, 20, 8, 1};
    int n = 5;
    heapSort(heap, 5);
    for (int i = 0; i < n; i++){
        cout << heap[i] << " ";  
    }
    return 0;
}
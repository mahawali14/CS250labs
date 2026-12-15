#include <iostream>
using namespace std;

// Function to maintain the heap property
void heapifyDown(int arr[], int n, int i, bool isMinHeap)
{
    int target = i;

    int left = 2 * i + 1;
    int right = 2 * i + 2;

    // Find the smallest or largest among parent and children
    if (left < n)
    {
        if (isMinHeap && arr[left] < arr[target])
            target = left;

        if (!isMinHeap && arr[left] > arr[target])
            target = left;
    }

    if (right < n)
    {
        if (isMinHeap && arr[right] < arr[target])
            target = right;

        if (!isMinHeap && arr[right] > arr[target])
            target = right;
    }

    // Swap and continue heapifying if required
    if (target != i)
    {
        int temp = arr[i];
        arr[i] = arr[target];
        arr[target] = temp;

        heapifyDown(arr, n, target, isMinHeap);
    }
}

// Function to build the heap
void buildHeap(int arr[], int n, bool isMinHeap)
{
    // Start from the last non-leaf node
    for (int i = n / 2 - 1; i >= 0; i--)
    {
        heapifyDown(arr, n, i, isMinHeap);
    }
}

// Function to display the array
void displayArray(int arr[], int n)
{
    cout << "Heap array: ";

    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }

    cout << endl;
}

int main()
{
    int n;

    cout << "Enter the number of elements: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid array size!" << endl;
        return 0;
    }

    int* arr = new int[n];

    cout << "Enter " << n << " elements: ";

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    int choice;

    cout << "\nChoose Heap Type:" << endl;
    cout << "1. Min-Heap" << endl;
    cout << "2. Max-Heap" << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    if (choice != 1 && choice != 2)
    {
        cout << "Invalid choice!" << endl;
        delete[] arr;
        return 0;
    }

    bool isMinHeap = (choice == 1);

    buildHeap(arr, n, isMinHeap);

    cout << "\nHeap successfully created!" << endl;

    if (isMinHeap)
        cout << "Heap Type: Min-Heap" << endl;
    else
        cout << "Heap Type: Max-Heap" << endl;

    displayArray(arr, n);

    delete[] arr;

    return 0;
}

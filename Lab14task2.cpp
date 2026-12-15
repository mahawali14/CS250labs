#include <iostream>
using namespace std;

void swapColumns(int** arr, int rows, int col1, int col2)
{
    for (int i = 0; i < rows; i++)
    {
        int temp = arr[i][col1];
        arr[i][col1] = arr[i][col2];
        arr[i][col2] = temp;
    }
}

void sortColumns(int** arr, int rows, int cols,
                 int selectedRow, bool ascending)
{
    for (int i = 0; i < cols - 1; i++)
    {
        for (int j = 0; j < cols - i - 1; j++)
        {
            bool shouldSwap = false;

            if (ascending)
            {
                if (arr[selectedRow][j] > arr[selectedRow][j + 1])
                    shouldSwap = true;
            }
            else
            {
                if (arr[selectedRow][j] < arr[selectedRow][j + 1])
                    shouldSwap = true;
            }

            if (shouldSwap)
            {
                swapColumns(arr, rows, j, j + 1);
            }
        }
    }
}

void displayArray(int** arr, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cout << arr[i][j] << "\t";
        }
        cout << endl;
    }
}

int main()
{
    int rows, cols;

    cout << "Enter number of rows: ";
    cin >> rows;

    cout << "Enter number of columns: ";
    cin >> cols;

    if (rows <= 0 || cols <= 0)
    {
        cout << "Invalid dimensions!" << endl;
        return 0;
    }

    int** arr = new int*[rows];

    for (int i = 0; i < rows; i++)
        arr[i] = new int[cols];

    cout << "\nEnter array elements:\n";

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
            cin >> arr[i][j];
    }

    cout << "\nOriginal Array:\n";
    displayArray(arr, rows, cols);

    int selectedRow;

    cout << "\nEnter row index for sorting (0 to "
         << rows - 1 << "): ";
    cin >> selectedRow;

    if (selectedRow < 0 || selectedRow >= rows)
    {
        cout << "Invalid row index!" << endl;

        for (int i = 0; i < rows; i++)
            delete[] arr[i];

        delete[] arr;
        return 0;
    }

    int choice;

    cout << "\n1. Ascending" << endl;
    cout << "2. Descending" << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    if (choice != 1 && choice != 2)
    {
        cout << "Invalid sorting choice!" << endl;

        for (int i = 0; i < rows; i++)
            delete[] arr[i];

        delete[] arr;
        return 0;
    }

    bool ascending = (choice == 1);

    sortColumns(arr, rows, cols, selectedRow, ascending);

    cout << "\nSorted Array:\n";
    displayArray(arr, rows, cols);

    for (int i = 0; i < rows; i++)
        delete[] arr[i];

    delete[] arr;

    return 0;
}

#include <iostream>
#include <string>
using namespace std;

const int MAX = 100;

struct Student
{
    string name;
    int marks;
};

void display(Student s[], int n)
{
    for (int i = 0; i < n; i++)
        cout << s[i].name << " : " << s[i].marks << endl;
}

void copyList(Student from[], Student to[], int n)
{
    for (int i = 0; i < n; i++)
        to[i] = from[i];
}

void bubbleSort(Student s[], int n, int &comp, int &swaps)
{
    for (int i = 0; i < n - 1; i++)
    {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++)
        {
            comp++;
            if (s[j].marks < s[j + 1].marks)
            {
                swap(s[j], s[j + 1]);
                swaps++;
                swapped = true;
            }
        }
        if (!swapped) // already sorted
            break;
    }
}

void selectionSort(Student s[], int n, int &comp, int &swaps)
{
    for (int i = 0; i < n - 1; i++)
    {
        int largest = i;
        for (int j = i + 1; j < n; j++)
        {
            comp++;
            if (s[j].marks > s[largest].marks)
                largest = j;
        }
        if (largest != i)
        {
            swap(s[i], s[largest]);
            swaps++;
        }
    }
}

void insertionSort(Student s[], int n, int &comp, int &swaps)
{
    // uses adjacent swaps so they can be counted
    for (int i = 1; i < n; i++)
    {
        for (int j = i; j > 0; j--)
        {
            comp++;
            if (s[j].marks <= s[j - 1].marks)
                break;
            swap(s[j], s[j - 1]);
            swaps++;
        }
    }
}

bool isSorted(Student s[], int n)
{
    for (int i = 0; i < n - 1; i++)
        if (s[i].marks < s[i + 1].marks)
            return false;
    return true;
}

void showResult(string title, Student s[], int n, int comp, int swaps)
{
    cout << "\n"
         << title << endl;
    display(s, n);
    cout << "Comparisons: " << comp << endl;
    cout << "Swaps: " << swaps << endl;
    cout << "Sorted: " << (isSorted(s, n) ? "Yes" : "No") << endl;
}

int main()
{
    Student original[MAX], b[MAX], s[MAX], ins[MAX];
    int n;

    cout << "Enter number of students: ";
    if (!(cin >> n) || n <= 0 || n > MAX)
    {
        cout << "Invalid number" << endl;
        return 1;
    }

    cout << "Enter name and marks:" << endl;
    for (int i = 0; i < n; i++)
    {
        if (!(cin >> original[i].name >> original[i].marks))
        {
            cout << "Invalid input" << endl;
            return 1;
        }
    }

    cout << "\nOriginal List" << endl;
    display(original, n);

    copyList(original, b, n);
    copyList(original, s, n);
    copyList(original, ins, n);

    int bc = 0, bs = 0, sc = 0, ss = 0, ic = 0, is = 0;
    bubbleSort(b, n, bc, bs);
    selectionSort(s, n, sc, ss);
    insertionSort(ins, n, ic, is);

    showResult("Bubble Sort", b, n, bc, bs);
    showResult("Selection Sort", s, n, sc, ss);
    showResult("Insertion Sort", ins, n, ic, is);
    return 0;
}

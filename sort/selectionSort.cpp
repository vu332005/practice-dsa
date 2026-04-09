#include <bits/stdc++.h>
using namespace std;

void selectionSort(int arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int idx_min = i;
        for (int j = i + 1; j < n; j++)
        {
            if (arr[j] < arr[idx_min])
            {
                idx_min = j;
            }
        }
        swap(arr[idx_min], arr[i]);
    }
}

int main()
{
    cout << "vui long nhap sp phan tu cua mang: ";
    int n;
    cin >> n;
    int a[n];
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }

    selectionSort(a, n);

    cout << "mang sau khi sap xep la : ";
    for (int i = 0; i < n; i++)
    {
        cout << a[i] << " ";
    }
}
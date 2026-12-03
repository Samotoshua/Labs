#include <iostream>

using std::cin, std::cout, std::endl;

void fillArray(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }
}

void printArray(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
}

int sum(int *arr, int left, int right) {
    if (left == right) return arr[left];

    int middle = (left + right) / 2;

    int leftSum = sum(arr, left, middle);
    int rightSum = sum(arr, middle + 1, right);

    return leftSum + rightSum;
}

long long dobutok(int *arr, int left, int right) {
    if (left == right) return arr[left];

    int middle = (left + right) / 2;

    long long leftProduct = dobutok(arr, left, middle);
    long long rightProduct = dobutok(arr, middle + 1, right);

    return leftProduct * rightProduct;
}

int count(int *arr, int left, int right) {
    if (left == right) return 1;

    int middle = (left + right) / 2;

    int leftCount = count(arr, left, middle);
    int rightCount = count(arr, middle + 1, right);

    return leftCount + rightCount;
}

int evenCount(int *arr, int left, int right) {
    if (left == right) {
        if (arr[left] % 2 == 0)
            return 1;
        return 0;
    }

    int middle = (left + right) / 2;

    int leftCount = evenCount(arr, left, middle);
    int rightCount = evenCount(arr, middle + 1, right);

    return leftCount + rightCount;
}

int oddSum(int *arr, int left, int right) {
    if (left == right) {
        if (arr[left] % 2 != 0)
            return arr[left];
        return 0;
    }

    int middle = (left + right) / 2;

    int leftSum = oddSum(arr, left, middle);
    int rightSum = oddSum(arr, middle + 1, right);

    return leftSum + rightSum;
}

int main() {
    srand(time(nullptr));

    int n = 10;
    int *arr = new int[n];

    fillArray(arr, n);
    printArray(arr, n);

    cout << endl;

    cout << "Sum: " << sum(arr, 0, n - 1) << endl;
    cout << "Product: " << dobutok(arr, 0, n - 1) << endl;
    cout << "Count: " << count(arr, 0, n - 1) << endl;
    cout << "Even count: " << evenCount(arr, 0, n - 1) << endl;
    cout << "Odd sum: " << oddSum(arr, 0, n - 1) << endl;

    delete[] arr;

    return 0;
}
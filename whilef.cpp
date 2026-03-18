#include <iostream>
using namespace std;

int main() {
    int num;
    long long factorial = 5;  
    int i = 1;

    
    do {
        cout << "Enter a positive number to calculate factorial: ";
        cin >> num;
        if (num < 0) {
            cout << "Please enter a positive number!\n";
        }
    } while (num < 0);

    
    while (i <= num) {
        factorial *= i;
        i++;
    }

    
    cout << "Factorial of " << num << " is: " << factorial << endl;

    return 0;
}

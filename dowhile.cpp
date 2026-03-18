#include <iostream>
using namespace std;
int main()
{
    int n = 0;
    int i = 1;
    int factorial = 1;
    
    do{
        factorial *= i;
        
    }
    while (++i <= n);
    cout << factorial <<endl;

}
#include <iostream>
using namespace std;

int fibo_recur(int num)
{
    if(num==1){
        return 1;
    }
    else if(num==0){
        return 0;
    }
    else
    {
        return fibo_recur(num-1)+fibo_recur(num-2);
    }
}

void fibo(int num)
{
    int a=0,b=1,c;
    cout<<a<<" "<<b<<" ";
    for(int i=2;i<num;i++){
        c=a+b;
        cout<<c<<" ";
        a=b;
        b=c;
    }
}

void TowerOfHanoi(int n, char source, char destination, char auxiliary) {
    if (n == 1) {
        cout << "Move disc 1 from " << source << " to " << destination << endl;
        return;
    }

    TowerOfHanoi(n - 1, source, auxiliary, destination); // Step 1
    cout << "Move disc " << n << " from " << source << " to " << destination << endl; // Step 2
    TowerOfHanoi(n - 1, auxiliary, destination, source); // Step 3
}

int main()
{   
    int choice;
    int flag;
    int n;
    char a='A',b='B',c='C';
    cout<<"Enter the appropriate choice: \n"<<"1. Fibonacci \n"<<"2. Tower of Hanoi \n";
    cin>>choice;
    switch (choice)
    {
        case 1:
        cout<<"Enter the appropriate choice: \n"<<"1. Recursive \n"<<"2. Non-Recursive \n";
        cin>>flag;
        switch (flag)
        {
            case 1:
            cout<<"Enter the number of terms: ";
            cin>>n;
            for(int i=0;i<n;i++)
            {
            cout<<fibo_recur(i)<<" ";
            }
            break;
            case 2:
            cout<<"Enter the number of terms: ";
            cin>>n;
            fibo(n);
            break;
            default:
            cout << "Invalid choice!\n";
            break;
        }
        break;
        case 2:
        cout<<"Enter the number of discs ";
        cin>>n;
        TowerOfHanoi(n,a,b,c);
        break;
        default:
        cout << "Invalid choice!\n";
        break;
    } 
    return 0;
}


// Enter the appropriate choice: 
// 1. Fibonacci 
// 2. Tower of Hanoi 
// 1
// Enter the appropriate choice: 
// 1. Recursive 
// 2. Non-Recursive 
// 1
// Enter the number of terms: 5
// 0 1 1 2 3 
// Enter the appropriate choice: 
// 1. Fibonacci 
// 2. Tower of Hanoi 
// 1
// Enter the appropriate choice: 
// 1. Recursive 
// 2. Non-Recursive 
// 2
// Enter the number of terms: 5
// 0 1 1 2 3

// Enter the appropriate choice: 
// 1. Fibonacci 
// 2. Tower of Hanoi 
// 2
// Enter the number of discs 3
// Move disc 1 from A to B
// Move disc 2 from A to C
// Move disc 1 from B to C
// Move disc 3 from A to B
// Move disc 1 from C to A
// Move disc 2 from C to B
// Move disc 1 from A to B
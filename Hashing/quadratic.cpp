// Quadratic probing
#include<iostream>
using namespace std;
#define N 10

int main()
{
    int hashTable[N];
    for(int i=0; i<N; i++)
    {
        hashTable[i] = -1;
    }
    int n, key, index;
    cout<< "Enter the number of elements: ";
    cin>>n;
    for(int i=0; i<n; i++)
    {
        cout << "Enter key: ";
        cin >> key;
        
        index = key % N;
        
        int j = 0;
       while(j < N &&
              hashTable[(index + j*j) % N] != -1)
        {
            j++;
        }

        if(j < N)
        {
            hashTable[(index + j*j) % N] = key;
        }
        else
        {
            cout << "Hash Table is Full or no position found!"
                 << endl;
        }
    }
    cout<< " \thashTable "<<endl;
     for(int i=0; i<N; i++)
    {
        cout << i << " --> ";

        if(hashTable[i] == -1)
            cout << "Empty";
        else
            cout << hashTable[i];

        cout << endl;
    }
    
}

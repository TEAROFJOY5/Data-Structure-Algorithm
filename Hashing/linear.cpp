// Linear probing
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
        while(hashTable[index] != -1)
        {
            index = (index + 1) % N;
            
        }
        hashTable[index] = key;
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

#include<iostream>
using namespace std;
// This porgram is for hashing
// Quadratic probing is used here.
int hashTable[10] ;
static  int i = 0;
void insert(int ind, int key);
void hashing(int key)
{
    
    int index = key % 10;
   
    if(hashTable[index] == -1)
    {
        insert(index, key);
        return;
    } else{
        cout<< "Collision occurred for key " << key << " at index " << index << endl;
        cout<< "Probing for next available index using quadratic probing..." << endl;
       while(i<10)
        { if(hashTable[(index+ i*i)%10] == -1)    i++;
          
           insert((index + i*i) % 10, key);
           return ;
       }
       
    }
}

void insert(int ind, int key)
{
    hashTable[ind] = key;
    cout<< "Key " << key << " inserted at index " << ind << endl;
}
void displayHashTable()
{
    cout << "Hash Table: " << endl;
    for(int i=0; i<10; i++)
    {
        if(hashTable[i] != -1)
            cout << "Index " << i << ": " << hashTable[i] << endl;
        else
            cout << "Index " << i << ": " << "Empty" << endl;
    }
}
int main()
{
    int arr[] = {199,424,92,643,232};
    for(int i=0; i<10; i++)
    {
        hashTable[i] = -1;
    }
    for(int i=0; i<10; i++)
    {
        hashing(arr[i]);  // -1 will show empty.
    }
    displayHashTable();
}

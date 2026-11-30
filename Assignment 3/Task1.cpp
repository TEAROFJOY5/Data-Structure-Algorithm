
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int WORD_COUNT = 10;

// Sort words according to their length using Radix Sort
void sortByLength(string data[], int size)
{
    int largest = 0;

    for(int i = 0; i < size; i++)
    {
        if(data[i].length() > largest)
            largest = data[i].length();
    }

    string *temp = new string[size];

    for(int place = 1; largest / place > 0; place *= 10)
    {
        int frequency[10] = {0};

        for(int i = 0; i < size; i++)
        {
            int digit = (data[i].length() / place) % 10;
            frequency[digit]++;
        }

        for(int i = 1; i < 10; i++)
            frequency[i] += frequency[i - 1];

        for(int i = size - 1; i >= 0; i--)
        {
            int digit = (data[i].length() / place) % 10;

            temp[frequency[digit] - 1] = data[i];
            frequency[digit]--;
        }

        for(int i = 0; i < size; i++)
            data[i] = temp[i];
    }

    delete[] temp;
}


// Hash Table implementation using Double Hashing
class WordStorage
{
private:

    string *entries;
    int *attempts;
    bool *filled;

    int capacity;
    int wordCount;

    int offset = 18;

    // Generate hash key from ASCII values
    int generateKey(string text)
    {
        int value = 0;

        for(int i = 0; i < text.length(); i++)
            value += (int)text[i];

        return value + offset;
    }

    // Primary hash function
    int primaryHash(int value)
    {
        return value % capacity;
    }

    // Secondary hash function
    int secondaryHash(int value)
    {
        return 7 - (value % 7);
    }

    // Place an element using double hashing
    bool addEntry(string text)
    {
        int code = generateKey(text);

        int start = primaryHash(code);
        int step = secondaryHash(code);

        for(int j = 0; j < capacity; j++)
        {
            int position = (start + j * step) % capacity;

            if(!filled[position])
            {
                entries[position] = text;
                filled[position] = true;
                attempts[position] = j + 1;

                wordCount++;
                return true;
            }
        }

        return false;
    }

    // Determine whether a number is prime
    bool checkPrime(int number)
    {
        if(number < 2)
            return false;

        for(int i = 2; i * i <= number; i++)
        {
            if(number % i == 0)
                return false;
        }

        return true;
    }

    // Calculate the next prime number
    int getNextPrime(int number)
    {
        number++;

        while(!checkPrime(number))
            number++;

        return number;
    }

    // Expand the table and insert existing entries again
    void expandTable()
    {
        string *previousEntries = entries;
        bool *previousFilled = filled;

        int previousCapacity = capacity;

        capacity = getNextPrime(2 * capacity);
        wordCount = 0;

        entries = new string[capacity];
        filled = new bool[capacity];
        attempts = new int[capacity];

        for(int i = 0; i < capacity; i++)
        {
            filled[i] = false;
            attempts[i] = 0;
        }

        for(int i = 0; i < previousCapacity; i++)
        {
            if(previousFilled[i])
                addEntry(previousEntries[i]);
        }

        delete[] previousEntries;
        delete[] previousFilled;
    }

public:

    // Constructor
    WordStorage(int initialCapacity)
    {
        capacity = initialCapacity;
        wordCount = 0;

        entries = new string[capacity];
        filled = new bool[capacity];
        attempts = new int[capacity];

        for(int i = 0; i < capacity; i++)
        {
            filled[i] = false;
            attempts[i] = 0;
        }
    }

    // Destructor
    ~WordStorage()
    {
        delete[] entries;
        delete[] filled;
        delete[] attempts;
    }

    // Add a new word
    void addWord(string text)
    {
        int position, trial;

        if(findWord(text, position, trial))
        {
            cout << "[NOTICE] " << text
                 << " is already stored.\n";
            return;
        }

        if(!addEntry(text))
        {
            cout << "[ERROR] Unable to store: "
                 << text << endl;
            return;
        }

        cout << "[SUCCESS] " << text
             << " added to storage.\n";

        double occupancy = (double)wordCount / capacity;

        if(occupancy > 0.7)
        {
            cout << "\n[INFO] Expanding storage capacity...\n";
            expandTable();
        }
    }

    // Find a word in the table
    bool findWord(string text, int &position, int &trial)
    {
        int code = generateKey(text);

        int start = primaryHash(code);
        int step = secondaryHash(code);

        for(int j = 0; j < capacity; j++)
        {
            position = (start + j * step) % capacity;
            trial = j + 1;

            if(!filled[position])
                return false;

            if(entries[position] == text)
                return true;
        }

        return false;
    }

    // Print the contents of the table
    void printStorage()
    {
        cout << "\n";
        cout << "===============================================\n";
        cout << "              WORD STORAGE REPORT              \n";
        cout << "===============================================\n";

        cout << left
             << setw(12) << "Position"
             << setw(20) << "Stored Word"
             << setw(12) << "Length"
             << "Attempts\n";

        cout << "-----------------------------------------------\n";

        for(int i = 0; i < capacity; i++)
        {
            if(filled[i])
            {
                cout << left
                     << setw(12) << i
                     << setw(20) << entries[i]
                     << setw(12) << entries[i].length()
                     << attempts[i] << endl;
            }
        }

        double occupancy = (double)wordCount / capacity;

        cout << "-----------------------------------------------\n";
        cout << "Current Capacity : " << capacity << endl;
        cout << "Stored Words     : " << wordCount << endl;
        cout << "Load Percentage  : " << fixed
             << setprecision(2) << occupancy * 100 << "%\n";

        cout << "===============================================\n";
    }
};


// Main driver
int main()
{
    string vocabulary[WORD_COUNT] =
    {
        "Kindness",
        "Politeness",
        "Understandable",
        "Empathy",
        "Knowledge",
        "Gratitude",
        "Patience",
        "Righteous",
        "Appreciate",
        "Easy"
    };

    cout << "\n========== ORIGINAL WORD COLLECTION ==========\n";

    for(int i = 0; i < WORD_COUNT; i++)
        cout << vocabulary[i] << "  ";

    // Sort the words
    sortByLength(vocabulary, WORD_COUNT);

    cout << "\n\n========== SORTED WORD COLLECTION ==========\n";

    for(int i = 0; i < WORD_COUNT; i++)
    {
        cout << vocabulary[i]
             << " [" << vocabulary[i].length() << "]  ";
    }

    // Initialize hash table
    WordStorage dictionary(20);

    // Store sorted words
    cout << "\n\n========== ADDING WORDS TO STORAGE ==========\n";

    for(int i = 0; i < WORD_COUNT; i++)
        dictionary.addWord(vocabulary[i]);

    // Show table contents
    dictionary.printStorage();

    // Search for an existing word
    int location, totalAttempts;

    cout << "\n========== WORD SEARCH RESULTS ==========\n";

    cout << "\nSearching for: Empathy\n";

    if(dictionary.findWord("Empathy", location, totalAttempts))
    {
        cout << "Result       : Found\n";
        cout << "Table Slot   : " << location << endl;
        cout << "Search Steps : " << totalAttempts << endl;
    }
    else
    {
        cout << "Result       : Not found\n";
    }

    // Search for a missing word
    cout << "\nSearching for: Courage\n";

    if(dictionary.findWord("Courage", location, totalAttempts))
    {
        cout << "Result       : Found\n";
        cout << "Table Slot   : " << location << endl;
        cout << "Search Steps : " << totalAttempts << endl;
    }
    else
    {
        cout << "Result       : Word is not present in storage.\n";
    }

    cout << "\n========== PROGRAM FINISHED ==========\n";

    return 0;
}

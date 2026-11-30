
#include <iostream>
#include <string>
using namespace std;

const int COURSE_TOTAL = 6;


// Course information
struct CourseInfo
{
    string code;
    string enrolledStudents[4];
    int totalStudents;
};


// Linked list structure
struct CourseNode
{
    string code;
    string *studentList;
    int studentTotal;

    CourseNode *nextNode;
};


// Partition function for Quick Sort
int divideCourses(CourseInfo records[], int start, int end)
{
    int pivotValue = records[start].totalStudents;

    int left = start - 1;
    int right = end + 1;

    while(true)
    {
        do
        {
            left++;
        }
        while(records[left].totalStudents < pivotValue);

        do
        {
            right--;
        }
        while(records[right].totalStudents > pivotValue);

        if(left >= right)
            return right;

        CourseInfo temporary = records[left];
        records[left] = records[right];
        records[right] = temporary;
    }
}


// Sort courses according to student count
void arrangeCourses(CourseInfo records[], int start, int end)
{
    if(start < end)
    {
        int pivotPosition = divideCourses(records, start, end);

        arrangeCourses(records, start, pivotPosition);
        arrangeCourses(records, pivotPosition + 1, end);
    }
}


// Course Hash Table
class CourseRegistry
{
private:

    CourseNode **buckets;

    int capacity;
    int courseCount;


    // Generate hash value using numeric digits
    int calculateKey(string course)
    {
        int digitSum = 0;

        for(int i = 0; i < course.length(); i++)
        {
            if(course[i] >= '0' && course[i] <= '9')
            {
                digitSum += course[i] - '0';
            }
        }

        return digitSum;
    }


    // Find bucket position
    int findBucket(string course)
    {
        return calculateKey(course) % capacity;
    }


    // Check whether a number is prime
    bool primeCheck(int value)
    {
        if(value < 2)
            return false;

        for(int i = 2; i * i <= value; i++)
        {
            if(value % i == 0)
                return false;
        }

        return true;
    }


    // Get next prime number
    int followingPrime(int value)
    {
        value++;

        while(!primeCheck(value))
            value++;

        return value;
    }


    // Increase capacity and redistribute existing nodes
    void expandRegistry()
    {
        CourseNode **previousBuckets = buckets;

        int previousCapacity = capacity;

        capacity = followingPrime(2 * capacity);

        buckets = new CourseNode*[capacity];

        for(int i = 0; i < capacity; i++)
            buckets[i] = NULL;


        // Reinsert existing nodes into new buckets
        for(int i = 0; i < previousCapacity; i++)
        {
            CourseNode *current = previousBuckets[i];

            while(current != NULL)
            {
                CourseNode *movingNode = current;

                current = current->nextNode;

                int position = findBucket(movingNode->code);

                movingNode->nextNode = buckets[position];

                buckets[position] = movingNode;
            }
        }

        delete[] previousBuckets;

        cout << "\n[NOTICE] Registry capacity increased.";
        cout << "\nUpdated Capacity: " << capacity << endl;
    }


public:

    // Initialize hash table
    CourseRegistry(int initialSize)
    {
        capacity = initialSize;
        courseCount = 0;

        buckets = new CourseNode*[capacity];

        for(int i = 0; i < capacity; i++)
            buckets[i] = NULL;
    }


    // Add a course with its students
    void addCourse(string course,
                   string studentNames[],
                   int numberOfStudents)
    {
        int position = findBucket(course);

        // Verify duplicate course code
        CourseNode *current = buckets[position];

        while(current != NULL)
        {
            if(current->code == course)
            {
                cout << "[EXISTS] " << course
                     << " is already registered.\n";
                return;
            }

            current = current->nextNode;
        }


        // Allocate a new course node
        CourseNode *newEntry = new CourseNode;

        newEntry->code = course;
        newEntry->studentTotal = numberOfStudents;

        newEntry->studentList = new string[numberOfStudents];

        for(int i = 0; i < numberOfStudents; i++)
        {
            newEntry->studentList[i] = studentNames[i];
        }

        newEntry->nextNode = NULL;


        // Add node at the end of the linked list
        if(buckets[position] == NULL)
        {
            buckets[position] = newEntry;
        }
        else
        {
            CourseNode *last = buckets[position];

            while(last->nextNode != NULL)
                last = last->nextNode;

            last->nextNode = newEntry;
        }

        courseCount++;

        cout << "[ADDED] Course: " << course
             << " | Bucket: " << position << endl;


        // Calculate load factor
        double occupancy = (double)courseCount / capacity;

        if(occupancy > 0.7)
        {
            cout << "[WARNING] Load threshold exceeded.\n";

            expandRegistry();
        }
    }


    // Print complete hash table
    void showRegistry()
    {
        cout << "\n";
        cout << "================================================\n";
        cout << "               COURSE REGISTRY                  \n";
        cout << "================================================\n";

        for(int i = 0; i < capacity; i++)
        {
            cout << "\nBucket [" << i << "]\n";
            cout << "----------------------------------------\n";

            CourseNode *current = buckets[i];

            int nodeCount = 0;

            if(current == NULL)
            {
                cout << "No course assigned.\n";
            }

            while(current != NULL)
            {
                cout << "Course Code    : "
                     << current->code << endl;

                cout << "Enrolled Names : ";

                for(int j = 0; j < current->studentTotal; j++)
                {
                    cout << current->studentList[j];

                    if(j < current->studentTotal - 1)
                        cout << ", ";
                }

                cout << "\nStudent Total  : "
                     << current->studentTotal << endl;

                cout << "----------------------------------------\n";

                nodeCount++;

                current = current->nextNode;
            }

            cout << "Nodes in Bucket: " << nodeCount << endl;
        }


        double occupancy = (double)courseCount / capacity;

        cout << "\n================================================\n";
        cout << "              REGISTRY STATISTICS               \n";
        cout << "================================================\n";

        cout << "Table Capacity : " << capacity << endl;
        cout << "Course Entries : " << courseCount << endl;
        cout << "Load Factor    : " << occupancy << endl;

        cout << "================================================\n";
    }


    // Release dynamically allocated memory
    ~CourseRegistry()
    {
        for(int i = 0; i < capacity; i++)
        {
            CourseNode *current = buckets[i];

            while(current != NULL)
            {
                CourseNode *temporary = current;

                current = current->nextNode;

                delete[] temporary->studentList;

                delete temporary;
            }
        }

        delete[] buckets;
    }
};


// Main execution
int main()
{
    CourseInfo courseData[COURSE_TOTAL] =
    {
        {"CS1001", {"Ali", "Maria"}, 2},

        {"CS102", {"Hassan"}, 1},

        {"CS103", {"Basheer", "Kamran"}, 2},

        {"CS104", {"Abdullah", "Ayesha", "Sana"}, 3},

        {"CS105", {"Fatima", "Saleem", "Saif", "Aftab"}, 4},

        {"CS502", {"Talha", "Khalid"}, 2}
    };


    // Display original course information
    cout << "\n========== UNSORTED COURSE LIST ==========\n";

    for(int i = 0; i < COURSE_TOTAL; i++)
    {
        cout << "Code: " << courseData[i].code
             << " | Enrolled: "
             << courseData[i].totalStudents << endl;
    }


    // Sort courses using Quick Sort
    arrangeCourses(courseData, 0, COURSE_TOTAL - 1);


    // Display sorted course information
    cout << "\n========== SORTED COURSE LIST ==========\n";

    for(int i = 0; i < COURSE_TOTAL; i++)
    {
        cout << "Code: " << courseData[i].code
             << " | Enrolled: "
             << courseData[i].totalStudents << endl;
    }


    // Create hash table with initial capacity of 7
    CourseRegistry registry(7);


    // Insert sorted course records
    cout << "\n========== COURSE REGISTRATION ==========\n";

    for(int i = 0; i < COURSE_TOTAL; i++)
    {
        registry.addCourse(
            courseData[i].code,
            courseData[i].enrolledStudents,
            courseData[i].totalStudents
        );
    }


    // Display final hash table
    cout << "\n========== FINAL REGISTRY ==========\n";

    registry.showRegistry();


    cout << "\n========== PROCESS COMPLETED ==========\n";

    return 0;
}

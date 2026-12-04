

#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <chrono>
#ifdef _WIN32
#include <windows.h>    

 
#endif

using namespace std;

#define MAX_NODES 20
#define MAX_STACK (MAX_NODES * MAX_NODES) // DFS may push a node more than once
#define NAME_LEN 30
#define MAX_HISTORY 10
#define INF 999999

// Copies text safely without writing beyond the destination array.
void copyText(char *destination, size_t capacity, const char *source)
{
    if (capacity == 0)
        return;

    size_t i = 0;
    while (i < capacity - 1 && source[i] != '\0')
    {
        destination[i] = source[i];
        i++;
    }
    destination[i] = '\0';
}

// ================= UI HELPERS =================
void color(int c)
{
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
#else
    (void)c; // colours only on Windows
#endif
}

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen()
{
    cout << "\nPress Enter to continue...";
    cin.get();
    if (cin.eof())
        exit(0);
}

void header(const char *t)
{
    color(11);
    cout << "\n========================================\n";
    cout << "   " << t << "\n";
    cout << "========================================\n\n";
    color(7);
}

void successMsg(const char *msg)
{
    color(10);
    cout << "\nSUCCESS: " << msg << "\n";
    color(7);
}

void errorMsg(const char *msg)
{
    color(12);
    cout << "\nERROR: " << msg << "\n";
    color(7);
}

void infoMsg(const char *msg)
{
    color(14);
    cout << "\nINFO: " << msg << "\n";
    color(7);
}

// ================= INPUT VALIDATION =================
// Reads a whole number between lo and hi. Keeps asking until the input is valid.
int readInt(const char *prompt, int lo, int hi)
{
    char input[100];

    while (true)
    {
        cout << prompt;
        cin.getline(input, sizeof(input));

        if (cin.eof())
            exit(0);

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            errorMsg("Input is too long. Please try again.");
            continue;
        }

        int i = 0;
        while (isspace((unsigned char)input[i]))
            i++;

        bool negative = false;
        if (input[i] == '-' || input[i] == '+')
        {
            negative = (input[i] == '-');
            i++;
        }

        if (!isdigit((unsigned char)input[i]))
        {
            errorMsg("Invalid input! Please enter a whole number.");
            continue;
        }

        long long value = 0;
        bool valid = true;
        long long limit = negative ? 2147483648LL : 2147483647LL;

        while (isdigit((unsigned char)input[i]))
        {
            int digit = input[i] - '0';

            if (value > (limit - digit) / 10)
                valid = false;
            else if (valid)
                value = value * 10 + digit;

            i++;
        }

        while (isspace((unsigned char)input[i]))
            i++;

        if (input[i] != '\0')
            valid = false;

        if (!valid)
        {
            errorMsg("Invalid input! Please enter a valid whole number.");
            continue;
        }

        if (negative)
            value = -value;

        if (value < lo || value > hi)
        {
            char msg[80];
            std::snprintf(msg, sizeof(msg), "Number must be between %d and %d.", lo, hi);
            errorMsg(msg);
            continue;
        }

        return (int)value;
    }
}

/* =======================
   BASIC DATA STRUCTURES
======================= */

/* ---------- STACK (LIFO) ---------- */
struct Stack
{
    int data[MAX_STACK];
    int top;
};

void initStack(Stack &s) { s.top = -1; }
bool isStackEmpty(Stack &s) { return s.top == -1; }

void push(Stack &s, int val)
{
    if (s.top < MAX_STACK - 1)
        s.data[++s.top] = val;
}

int pop(Stack &s)
{
    if (s.top >= 0)
        return s.data[s.top--];
    return -1;
}

/* ---------- QUEUE (FIFO) ---------- */
// BFS puts every location in the queue at most once, so MAX_NODES slots are enough.
struct Queue
{
    int data[MAX_NODES];
    int front, rear;
};

void initQueue(Queue &q) { q.front = q.rear = -1; }
bool isQueueEmpty(Queue &q) { return q.front == -1; }

void enqueue(Queue &q, int val)
{
    if (q.rear + 1 >= MAX_NODES)
        return;

    if (q.front == -1)
        q.front = 0;

    q.rear++;
    q.data[q.rear] = val;
}

int dequeue(Queue &q)
{
    if (!isQueueEmpty(q))
    {
        int val = q.data[q.front++];
        if (q.front > q.rear)
            q.front = q.rear = -1;
        return val;
    }
    return -1;
}

/* ---------- LINKED LIST (route history) ---------- */
// Newest search is inserted at the head. Only the last MAX_HISTORY are kept.
struct HistoryNode
{
    char text[160];
    HistoryNode *next;
};

HistoryNode *historyHead = NULL;
int historyCount = 0;

void addHistory(const char *text)
{
    HistoryNode *n = new HistoryNode;
    copyText(n->text, sizeof(n->text), text);
    n->next = historyHead; // insert at head
    historyHead = n;
    historyCount++;

    if (historyCount > MAX_HISTORY) // delete everything after the 10th node
    {
        HistoryNode *last = historyHead;
        for (int i = 1; i < MAX_HISTORY; i++)
            last = last->next;
        HistoryNode *p = last->next;
        last->next = NULL;
        while (p)
        {
            HistoryNode *nx = p->next;
            delete p;
            p = nx;
        }
        historyCount = MAX_HISTORY;
    }
}

void showHistory()
{
    header("ROUTE HISTORY (newest first)");
    if (historyHead == NULL)
    {
        infoMsg("No routes searched yet.");
        return;
    }
    int i = 1;
    for (HistoryNode *p = historyHead; p != NULL; p = p->next)
        cout << i++ << ". " << p->text << "\n";
}

void clearHistory()
{
    while (historyHead)
    {
        HistoryNode *nx = historyHead->next;
        delete historyHead;
        historyHead = nx;
    }
    historyCount = 0;
}

// ================= GRAPH (CITY MAP) =================
int adj[MAX_NODES][MAX_NODES]; // road length in km, INF = no road
char names[MAX_NODES][NAME_LEN];
int active[MAX_NODES]; // 1 = location exists, 0 = removed / unused slot
int nodeCount = 0;     // number of slots used (some may be removed)

void initGraph()
{
    for (int i = 0; i < MAX_NODES; i++)
    {
        active[i] = 0;
        names[i][0] = '\0';
        for (int j = 0; j < MAX_NODES; j++)
            adj[i][j] = (i == j) ? 0 : INF;
    }
    nodeCount = 0;
}

int activeCount()
{
    int c = 0;
    for (int i = 0; i < nodeCount; i++)
        if (active[i])
            c++;
    return c;
}

bool sameName(const char *a, const char *b) // not case sensitive
{
    if (strlen(a) != strlen(b))
        return false;
    for (int i = 0; a[i]; i++)
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i]))
            return false;
    return true;
}

// Returns the new location id, or -1 if it could not be added.
int addLocation(const char *name)
{
    bool hasLetter = false;
    for (int i = 0; name[i]; i++)
        if (!isspace((unsigned char)name[i]))
            hasLetter = true;
    if (!hasLetter)
    {
        errorMsg("Location name cannot be empty.");
        return -1;
    }
    if (strlen(name) >= NAME_LEN)
    {
        errorMsg("Location name is too long. Use at most 29 characters.");
        return -1;
    }
    for (int i = 0; i < nodeCount; i++)
        if (active[i] && sameName(names[i], name))
        {
            errorMsg("A location with this name already exists.");
            return -1;
        }

    int id = -1;
    for (int i = 0; i < nodeCount; i++) // reuse a removed slot first
        if (!active[i])
        {
            id = i;
            break;
        }
    if (id == -1)
    {
        if (nodeCount >= MAX_NODES)
        {
            errorMsg("The map is full! Remove a location first.");
            return -1;
        }
        id = nodeCount++;
    }

    copyText(names[id], NAME_LEN, name);
    active[id] = 1;
    for (int j = 0; j < MAX_NODES; j++) // new location has no roads yet
    {
        adj[id][j] = adj[j][id] = INF;
    }
    adj[id][id] = 0;
    return id;
}

void removeLocation(int id)
{
    active[id] = 0;
    for (int j = 0; j < MAX_NODES; j++)
        adj[id][j] = adj[j][id] = INF;
    adj[id][id] = 0;
}

void addRoad(int u, int v, int w) // two-way road
{
    adj[u][v] = adj[v][u] = w;
}

void removeRoad(int u, int v)
{
    adj[u][v] = adj[v][u] = INF;
}

void showLocations()
{
    color(14);
    cout << "LOCATIONS:\n";
    color(7);
    for (int i = 0; i < nodeCount; i++)
        if (active[i])
            cout << "  " << i << ". " << names[i] << "\n";
    cout << "\n";
}

// Asks for a location id. Returns -1 if the user cancels with -1.
int readLocation(const char *prompt)
{
    while (true)
    {
        int id = readInt(prompt, -1, 9999);
        if (id == -1)
            return -1;
        if (id < 0 || id >= nodeCount || !active[id])
        {
            errorMsg("Invalid location! No location has that number. (Enter -1 to cancel)");
            continue;
        }
        return id;
    }
}

void viewMap()
{
    header("CITY MAP");
    showLocations();

    color(14);
    cout << "ADJACENCY MATRIX (distance in km, X = no road):\n";
    color(7);
    cout << "     ";
    for (int j = 0; j < nodeCount; j++)
        if (active[j])
            printf("%4d", j);
    cout << "\n";
    for (int i = 0; i < nodeCount; i++)
    {
        if (!active[i])
            continue;
        printf("%4d ", i);
        for (int j = 0; j < nodeCount; j++)
        {
            if (!active[j])
                continue;
            if (adj[i][j] == INF)
            {
                color(12);
                printf("   X");
                color(7);
            }
            else
                printf("%4d", adj[i][j]);
        }
        cout << "\n";
    }

    color(14);
    cout << "\nADJACENCY LIST (roads from each location):\n";
    color(7);
    for (int i = 0; i < nodeCount; i++)
    {
        if (!active[i])
            continue;
        cout << names[i] << " -> ";
        bool any = false;
        for (int j = 0; j < nodeCount; j++)
            if (active[j] && i != j && adj[i][j] != INF)
            {
                if (any)
                    cout << ", ";
                cout << names[j] << " (" << adj[i][j] << " km)";
                any = true;
            }
        if (!any)
            cout << "no roads";
        cout << "\n";
    }
}

// ================= SEARCH ALGORITHMS =================
// All three fill the same global arrays:
//   parent[v] = the location we came from to reach v (-1 = not reached)
//   order[]   = the order in which locations were visited
int parent[MAX_NODES], visited[MAX_NODES], order[MAX_NODES], orderCount;
int dist[MAX_NODES]; // used only by Dijkstra

void resetSearch()
{
    for (int i = 0; i < MAX_NODES; i++)
    {
        dist[i] = INF;
        parent[i] = -1;
        visited[i] = 0;
    }
    orderCount = 0;
}

// ---- DIJKSTRA: always visit the closest unvisited location (shortest distance) ----
void dijkstra(int src, int dst)
{
    resetSearch();
    dist[src] = 0;

    for (int c = 0; c < nodeCount; c++)
    {
        int u = -1, mn = INF;
        for (int i = 0; i < nodeCount; i++)
            if (active[i] && !visited[i] && dist[i] < mn)
            {
                mn = dist[i];
                u = i;
            }
        if (u == -1)
            break; // nothing reachable is left
        visited[u] = 1;
        order[orderCount++] = u;
        if (u == dst)
            break;

        for (int v = 0; v < nodeCount; v++)
            if (active[v] && !visited[v] && adj[u][v] != INF &&
                dist[u] + adj[u][v] < dist[v])
            {
                dist[v] = dist[u] + adj[u][v];
                parent[v] = u;
            }
    }
}

// ---- BFS: visit all locations 1 road away, then 2 roads away, ... (uses a QUEUE) ----
void bfs(int src, int dst)
{
    resetSearch();
    Queue q;
    initQueue(q);

    visited[src] = 1;
    enqueue(q, src);

    while (!isQueueEmpty(q))
    {
        int u = dequeue(q);
        order[orderCount++] = u;
        if (u == dst)
            break;

        for (int v = 0; v < nodeCount; v++)
            if (active[v] && !visited[v] && adj[u][v] != INF)
            {
                visited[v] = 1;
                parent[v] = u;
                enqueue(q, v);
            }
    }
}

// ---- DFS: go as deep as possible, then backtrack (uses a STACK) ----
// A location is marked visited when it is POPPED. It may be pushed several times;
// the most recent push is popped first, and that push also set parent[v].
void dfs(int src, int dst)
{
    resetSearch();
    Stack s;
    initStack(s);
    push(s, src);

    while (!isStackEmpty(s))
    {
        int u = pop(s);
        if (visited[u])
            continue;
        visited[u] = 1;
        order[orderCount++] = u;
        if (u == dst)
            break;

        for (int v = nodeCount - 1; v >= 0; v--) // reverse so low ids are explored first
            if (active[v] && !visited[v] && adj[u][v] != INF)
            {
                parent[v] = u;
                push(s, v);
            }
    }
}

const char *algoName(int a)
{
    if (a == 1)
        return "Dijkstra";
    if (a == 2)
        return "BFS";
    return "DFS";
}

void runAlgorithm(int a, int src, int dst)
{
    if (a == 1)
        dijkstra(src, dst);
    else if (a == 2)
        bfs(src, dst);
    else
        dfs(src, dst);
}

bool routeFound(int src, int dst)
{
    return src == dst || parent[dst] != -1;
}

// Rebuilds the route src -> dst from parent[]. The parent links give the route
// BACKWARDS (dst ... src), so we push onto a STACK and pop to get it forwards.
int buildPath(int dst, int path[])
{
    Stack s;
    initStack(s);
    for (int v = dst; v != -1; v = parent[v])
        push(s, v);
    int len = 0;
    while (!isStackEmpty(s))
        path[len++] = pop(s);
    return len;
}

int pathDistance(const int path[], int len)
{
    int total = 0;
    for (int i = 1; i < len; i++)
        total += adj[path[i - 1]][path[i]];
    return total;
}

// ================= SHOWING RESULTS =================
void drawRoute(const int path[], int len)
{
    color(14);
    cout << "\nROUTE MAP:\n\n";
    color(7);
    for (int i = 0; i < len; i++)
    {
        cout << "  ";
        if (i == 0)
        {
            color(10);
            cout << "[START] ";
        }
        else if (i == len - 1)
        {
            color(12);
            cout << "[END]   ";
        }
        else
            cout << "        ";
        color(11);
        cout << "(" << names[path[i]] << ")\n";
        color(7);
        if (i < len - 1)
        {
            cout << "             |\n";
            cout << "             | " << adj[path[i]][path[i + 1]] << " km\n";
            cout << "             v\n";
        }
    }
}

void showVisitOrder()
{
    cout << "Search order (" << orderCount << " locations visited): ";
    for (int i = 0; i < orderCount; i++)
    {
        cout << names[order[i]];
        if (i < orderCount - 1)
            cout << " -> ";
    }
    cout << "\n";
}

void showSingleResult(int a, int src, int dst)
{
    char hist[160];
    runAlgorithm(a, src, dst);

    if (!routeFound(src, dst))
    {
        char msg[200];
        std::snprintf(msg, sizeof(msg), "NO ROUTE: %s cannot be reached from %s.", names[dst], names[src]);
        errorMsg(msg);
        cout << algoName(a) << " searched everything connected to " << names[src]
             << " (" << orderCount << " location(s)) and never found the destination.\n";
        cout << "Tip: the two places are not connected by roads. Add a road in the Edit Map menu.\n";
        showVisitOrder();
        std::snprintf(hist, sizeof(hist), "%s: %s -> %s | NO ROUTE", algoName(a), names[src], names[dst]);
        addHistory(hist);
        return;
    }

    int path[MAX_NODES];
    int len = buildPath(dst, path);
    int total = pathDistance(path, len);

    header(algoName(a));
    drawRoute(path, len);
    cout << "\n";
    color(10);
    cout << "TOTAL DISTANCE: " << total << " km   (" << len - 1 << " roads)\n";
    color(7);
    showVisitOrder();

    if (a == 2)
        infoMsg("BFS gives the route with the FEWEST roads, not always the shortest distance.");
    if (a == 3)
        infoMsg("DFS gives the first route it finds. It is often much longer than the shortest.");

    std::snprintf(hist, sizeof(hist), "%s: %s -> %s | %d km, %d roads", algoName(a), names[src], names[dst], total, len - 1);
    addHistory(hist);
}

void compareAll(int src, int dst)
{
    header("COMPARE ALL THREE ALGORITHMS");
    cout << "From " << names[src] << " to " << names[dst] << "\n\n";

    printf("%-10s %-10s %-7s %-9s %s\n", "Algorithm", "Distance", "Roads", "Visited", "Route");
    cout << "----------------------------------------------------------------------\n";

    int best = INF;
    for (int a = 1; a <= 3; a++)
    {
        runAlgorithm(a, src, dst);
        if (!routeFound(src, dst))
        {
            printf("%-10s %-10s %-7s %-9d %s\n", algoName(a), "-", "-", orderCount, "NO ROUTE");
            char hist[160];
            std::snprintf(hist, sizeof(hist), "%s: %s -> %s | NO ROUTE", algoName(a), names[src], names[dst]);
            addHistory(hist);
            continue;
        }
        int path[MAX_NODES];
        int len = buildPath(dst, path);
        int total = pathDistance(path, len);
        if (total < best)
            best = total;

        char dtext[20];
        std::snprintf(dtext, sizeof(dtext), "%d km", total);
        printf("%-10s %-10s %-7d %-9d ", algoName(a), dtext, len - 1, orderCount);
        for (int i = 0; i < len; i++)
        {
            cout << names[path[i]];
            if (i < len - 1)
                cout << " > ";
        }
        cout << "\n";

        char hist[160];
        std::snprintf(hist, sizeof(hist), "%s: %s -> %s | %d km, %d roads", algoName(a), names[src], names[dst], total, len - 1);
        addHistory(hist);
    }

    if (best == INF)
        errorMsg("No route exists between these two locations.");
    else
    {
        char msg[100];
        std::snprintf(msg, sizeof(msg), "Shortest possible distance: %d km (Dijkstra always finds it).", best);
        successMsg(msg);
    }
}

// ================= MENU ACTIONS =================
void findRoute()
{
    header("FIND ROUTE");
    if (activeCount() < 2)
    {
        errorMsg("The map needs at least 2 locations to find a route.");
        return;
    }
    showLocations();

    int src = readLocation("Start location number (-1 to cancel): ");
    if (src == -1)
        return;
    int dst = readLocation("Destination number (-1 to cancel): ");
    if (dst == -1)
        return;

    if (src == dst)
    {
        errorMsg("Start and destination are the same location. Nothing to route.");
        return;
    }

    cout << "\n1. Dijkstra (shortest distance)\n";
    cout << "2. BFS      (fewest roads)\n";
    cout << "3. DFS      (any route)\n";
    cout << "4. Compare all three\n";
    int a = readInt("Choose algorithm (1-4): ", 1, 4);

    if (a == 4)
        compareAll(src, dst);
    else
    {
        // algorithm numbers: menu 1,2,3 = Dijkstra, BFS, DFS
        showSingleResult(a, src, dst);
    }
}

void addLocationMenu()
{
    header("ADD LOCATION");
    char name[NAME_LEN];
    cout << "Location name: ";
    cin.getline(name, NAME_LEN);
    if (cin.eof())
        exit(0);
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
        errorMsg("Name is too long! Use at most 29 characters.");
        return;
    }
    int id = addLocation(name);
    if (id != -1)
    {
        char msg[100];
        std::snprintf(msg, sizeof(msg), "Location added with number %d. It has no roads yet - add one!", id);
        successMsg(msg);
    }
}

void removeLocationMenu()
{
    header("REMOVE LOCATION");
    if (activeCount() == 0)
    {
        errorMsg("There are no locations to remove.");
        return;
    }
    showLocations();
    int id = readLocation("Location number to remove (-1 to cancel): ");
    if (id == -1)
        return;
    cout << "Remove " << names[id] << " and all its roads?\n";
    int ok = readInt("1 = Yes, 0 = No: ", 0, 1);
    if (!ok)
    {
        infoMsg("Cancelled.");
        return;
    }
    char msg[100];
    std::snprintf(msg, sizeof(msg), "%s removed.", names[id]);
    removeLocation(id);
    successMsg(msg);
}

void addRoadMenu()
{
    header("ADD ROAD");
    if (activeCount() < 2)
    {
        errorMsg("You need at least 2 locations to add a road.");
        return;
    }
    showLocations();
    int u = readLocation("First location number (-1 to cancel): ");
    if (u == -1)
        return;
    int v = readLocation("Second location number (-1 to cancel): ");
    if (v == -1)
        return;
    if (u == v)
    {
        errorMsg("A road must connect two different locations.");
        return;
    }
    int w = readInt("Distance in km (1-500): ", 1, 500);

    bool existed = (adj[u][v] != INF);
    addRoad(u, v, w);
    char msg[160];
    std::snprintf(msg, sizeof(msg), "Road %s %s %s (%d km).", existed ? "updated between" : "added between", names[u], names[v], w);
    successMsg(msg);
}

void removeRoadMenu()
{
    header("REMOVE ROAD");
    showLocations();
    int u = readLocation("First location number (-1 to cancel): ");
    if (u == -1)
        return;
    int v = readLocation("Second location number (-1 to cancel): ");
    if (v == -1)
        return;
    if (u == v || adj[u][v] == INF)
    {
        errorMsg("There is no road between these two locations.");
        return;
    }
    removeRoad(u, v);
    char msg[160];
    std::snprintf(msg, sizeof(msg), "Road between %s and %s removed.", names[u], names[v]);
    successMsg(msg);
}

// ================= PERFORMANCE ANALYSIS =================
// Runs each algorithm on EVERY pair of locations, many times, and compares.
void performanceAnalysis()
{
    header("PERFORMANCE ANALYSIS");
    if (activeCount() < 2)
    {
        errorMsg("Need at least 2 locations for analysis.");
        return;
    }

    const int REPEATS = 500;
    double avgTime[4], avgVisited[4], avgDist[4], avgRoads[4];
    int found[4], pairs = 0;

    for (int a = 1; a <= 3; a++)
    {
        // 1) timing only (nothing else inside the timed loop)
        long long runs = 0;
        auto t0 = chrono::high_resolution_clock::now();
        for (int r = 0; r < REPEATS; r++)
            for (int s = 0; s < nodeCount; s++)
                for (int d = 0; d < nodeCount; d++)
                    if (active[s] && active[d] && s != d)
                    {
                        runAlgorithm(a, s, d);
                        runs++;
                    }
        auto t1 = chrono::high_resolution_clock::now();
        double micro = chrono::duration<double, std::micro>(t1 - t0).count();
        avgTime[a] = micro / static_cast<double>(runs);

        // 2) quality of the routes (one pass)
        double sumVisited = 0, sumDist = 0, sumRoads = 0;
        found[a] = 0;
        pairs = 0;
        for (int s = 0; s < nodeCount; s++)
            for (int d = 0; d < nodeCount; d++)
                if (active[s] && active[d] && s != d)
                {
                    pairs++;
                    runAlgorithm(a, s, d);
                    sumVisited += orderCount;
                    if (routeFound(s, d))
                    {
                        int path[MAX_NODES];
                        int len = buildPath(d, path);
                        sumDist += pathDistance(path, len);
                        sumRoads += len - 1;
                        found[a]++;
                    }
                }
        avgVisited[a] = sumVisited / pairs;
        avgDist[a] = found[a] ? sumDist / found[a] : 0;
        avgRoads[a] = found[a] ? sumRoads / found[a] : 0;
    }

    cout << "Tested every pair of locations (" << pairs << " pairs), each repeated "
         << REPEATS << " times.\n\n";
    printf("%-10s %-15s %-14s %-12s %-10s %s\n", "Algorithm", "Time/search(us)", "Avg visited", "Avg dist(km)", "Avg roads", "Routes found");
    cout << "---------------------------------------------------------------------------------\n";
    for (int a = 1; a <= 3; a++)
        printf("%-10s %-15.3f %-14.2f %-12.2f %-10.2f %d/%d\n", algoName(a), avgTime[a],
               avgVisited[a], avgDist[a], avgRoads[a], found[a], pairs);

    int fastest = 1;
    for (int a = 2; a <= 3; a++)
        if (avgTime[a] < avgTime[fastest])
            fastest = a;

    color(14);
    cout << "\nWHAT THE NUMBERS SHOW:\n";
    color(7);
    cout << "- Fastest on this map : " << algoName(fastest) << "\n";
    if (found[1] > 0)
    {
        cout << "- Shortest distance   : Dijkstra (" << avgDist[1] << " km on average)\n";
        cout << "- BFS routes are      : " << (avgDist[2] - avgDist[1]) << " km longer on average, but use the fewest roads\n";
        cout << "- DFS routes are      : " << (avgDist[3] - avgDist[1]) << " km longer on average (no guarantee at all)\n";
    }
    cout << "\nTime complexity with an adjacency matrix (V = locations):\n";
    cout << "  Dijkstra O(V^2)   BFS O(V^2)   DFS O(V^2)\n";
    cout << "Dijkstra does a little extra work (finding the closest location each step),\n";
    cout << "but it is the only one that guarantees the shortest DISTANCE.\n";
    cout << "Times are tiny because the map is small; they grow quickly on bigger maps.\n";
}

// ================= MENUS =================
void editMenu()
{
    int ch;
    do
    {
        clearScreen();
        header("EDIT MAP");
        cout << "1. Add Location\n";
        cout << "2. Remove Location\n";
        cout << "3. Add Road\n";
        cout << "4. Remove Road\n";
        cout << "0. Back\n";
        ch = readInt("\nEnter choice (0-4): ", 0, 4);

        switch (ch)
        {
        case 1:
            addLocationMenu();
            pauseScreen();
            break;
        case 2:
            removeLocationMenu();
            pauseScreen();
            break;
        case 3:
            addRoadMenu();
            pauseScreen();
            break;
        case 4:
            removeRoadMenu();
            pauseScreen();
            break;
        }
    } while (ch != 0);
}

// ================= DEFAULT MAP =================
// Sample places with made-up distances, just to have a map to test with.
void loadDefaultMap()
{
    initGraph();
    addLocation("Saddar");             // 0
    addLocation("Clifton");            // 1
    addLocation("DHA");                // 2
    addLocation("Gulshan-e-Iqbal");    // 3
    addLocation("Jinnah Airport");     // 4
    addLocation("Karachi University"); // 5
    addLocation("Nazimabad");          // 6
    addLocation("North Nazimabad");    // 7
    addLocation("Malir");              // 8
    addLocation("Korangi");            // 9
    addLocation("Port Qasim");         // 10  (separate area: no road to the rest)
    addLocation("Bin Qasim Town");     // 11

    addRoad(0, 1, 6);
    addRoad(0, 2, 10);
    addRoad(1, 2, 5);
    addRoad(0, 6, 8);
    addRoad(6, 7, 4);
    addRoad(7, 3, 5);
    addRoad(0, 3, 20); // direct but long
    addRoad(3, 5, 6);
    addRoad(3, 4, 9);
    addRoad(5, 7, 7);
    addRoad(4, 8, 7);
    addRoad(3, 8, 11);
    addRoad(2, 9, 8);
    addRoad(8, 9, 10);
    addRoad(10, 11, 6);
}

// ================= MAIN =================
int main()
{
    loadDefaultMap();

    clearScreen();
    color(11);
    cout << "\n========================================\n";
    cout << "        CITY ROUTE FINDER\n";
    cout << "========================================\n\n";
    color(7);
    cout << "Finds routes between locations using:\n";
    cout << "  Dijkstra  - shortest distance   (heap-free, array version)\n";
    cout << "  BFS       - fewest roads        (uses a Queue)\n";
    cout << "  DFS       - any route           (uses a Stack)\n";
    cout << "Also: Linked List (route history), add/remove locations and roads,\n";
    cout << "      and a performance analysis of the three algorithms.\n";
    infoMsg("Sample map loaded. Port Qasim / Bin Qasim Town are NOT connected to the rest - try them to see the 'no route' message.");
    pauseScreen();

    int ch;
    do
    {
        clearScreen();
        header("MAIN MENU");
        cout << "Locations: " << activeCount() << "\n\n";
        cout << "1. View City Map\n";
        cout << "2. Find Route\n";
        cout << "3. Edit Map (add/remove locations and roads)\n";
        cout << "4. Route History\n";
        cout << "5. Performance Analysis\n";
        cout << "0. Exit\n";
        ch = readInt("\nEnter choice (0-5): ", 0, 5);

        switch (ch)
        {
        case 1:
            viewMap();
            pauseScreen();
            break;
        case 2:
            findRoute();
            pauseScreen();
            break;
        case 3:
            editMenu();
            break;
        case 4:
            showHistory();
            pauseScreen();
            break;
        case 5:
            performanceAnalysis();
            pauseScreen();
            break;
        }
    } while (ch != 0);

    clearHistory(); // free the linked list
    color(10);
    cout << "\nThank you for using City Route Finder!\n";
    color(7);
    return 0;
}
